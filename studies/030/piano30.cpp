// Integer MIDI ticks. Pass input from piano30.py. Counters and full pivot sets are observers only.
#include <cstdint>
#include <array>
#include <bitset>
#include <cassert>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;
constexpr int N=39,E=N*N,D=96,K=384;
using Bits=uint64_t;
using Flags=bitset<E>;
using Masks=array<Bits,E>;
using Vec=array<int,E>;
int pitch[N],stop;
vector<Flags> obs;
int pop(Bits m){return __builtin_popcountll(m);}
int single(Bits m){return pop(m)==1?__builtin_ctzll(m):-1;}
Bits bit(int x){return Bits(1)<<x;}
struct Fork{int t=-1,e=-1,x=-1,y=-1,check=-1;};
struct Stats{
 long long births=0,expires=0,tri=0,skipped=0,fired=0,read_due=0,used=0,accepted=0,
           tail_births=0,tail_read=0,tail_due=0,times=0,multi=0;
 int maxg=0,maxq=0,maxs=0,maxp=0,last=-1,g=0,f=0,q=0,s=0,p=0;
};
struct Model{
 int kind; // 0 flat, 1 birth, 2 latest
 Vec expiry{},pending{},via{},write_time{};
 array<Flags,D> alarms{};
 Flags stored,active,born;
 Masks witnesses{},full{};
 Stats st;
 Fork first;
 explicit Model(int k):kind(k){via.fill(-1);}
 void tick(int t,Fork force={}){
   Flags due=alarms[t%D],used;
   Flags& fresh=alarms[t%D];fresh.reset();
   array<Bits,N> outgoing{},incoming{};
   witnesses.fill(0);born.reset();
   Masks paths{};
   for(int e=0;e<E;e++)if(stored[e]&&!active[e]){
     outgoing[e/N]|=bit(e%N);incoming[e%N]|=bit(e/N);
   }
   auto proposal=[&](int a,int b,int c){
     int left=a*N+b,right=b*N+c;
     bool reject=via[left]==c||via[right]==a;
     assert(reject==(full[left]==bit(c)||full[right]==bit(a)));
     if(reject){++st.skipped;return;}
     if(first.t<0){
       auto trial=[&](int e,int x){
         if(first.t<0&&pop(full[e])>1&&(full[e]&bit(x))){
           first={write_time[e],e,x,__builtin_ctzll(full[e]^bit(x)),t};
         }
       };
       trial(left,c);trial(right,a);
     }
     witnesses[left]|=bit(c);paths[a*N+c]|=bit(b);
     used.set(left);used.set(right);++st.tri;
   };
   for(int e=0;e<E;e++)if(due[e]){
     int a=e/N,b=e%N;
     for(Bits m=outgoing[b]&~bit(a);m;m&=m-1)proposal(a,b,__builtin_ctzll(m));
     for(Bits m=incoming[a]&~bit(b);m;m&=m-1)proposal(__builtin_ctzll(m),a,b);
   }
   st.used+=used.count();st.read_due+=(due&used).count();st.fired+=due.count();
   if(t>stop-3*768){st.tail_read+=(due&used).count();st.tail_due+=due.count();}
   for(int e=0;e<E;e++){
     if(due[e]){--pending[e];--st.q;}
     bool external=obs[t][e];
     if(external||(paths[e]&&!used[e])){
       bool add=!stored[e];
       if(add&&!external){born.set(e);++st.births;st.last=t;if(t>stop-3*768)++st.tail_births;}
       if(kind==2||(kind==1&&add)){
         Bits m=external?0:paths[e];
         if(force.t==t&&force.e==e){
            assert(add&&(m&bit(force.x))&&(m&bit(force.y)));
            m=bit(force.x);
         }
         st.s-=via[e]>=0;st.p-=pop(full[e]);
         via[e]=single(m);full[e]=m;write_time[e]=t;
         st.s+=via[e]>=0;st.p+=pop(m);st.multi+=pop(m)>=2;
       }
       stored.set(e);expiry[e]=t+K;fresh.set(e);++pending[e];++st.q;++st.accepted;
     }else if(expiry[e]==t&&stored[e]){
       assert(!pending[e]);stored.reset(e);expiry[e]=0;++st.expires;
       st.s-=via[e]>=0;st.p-=pop(full[e]);full[e]=0;via[e]=-1;
     }
     active[e]=pending[e]>0;
   }
   st.times+=born.any();st.g=stored.count();st.f=active.count();
   st.maxg=max(st.maxg,st.g);st.maxs=max(st.maxs,st.s);st.maxp=max(st.maxp,st.p);st.maxq=max(st.maxq,st.q);
 }
};
struct Pair{
 long long common=0,diff_w=0,diff_g=0,diff_f=0;
 int first_w=-1,first_g=-1,first_f=-1,first_new=-1;
 void compare(const Model& a,const Model& b,int t){
   bool same=true;
   for(int e=0;e<E;e++){common+=pop(a.witnesses[e]&b.witnesses[e]);same&=a.witnesses[e]==b.witnesses[e];}
   if(!same){++diff_w;if(first_w<0)first_w=t;}
   if(a.stored!=b.stored){++diff_g;if(first_g<0)first_g=t;}
   if(a.active!=b.active){++diff_f;if(first_f<0)first_f=t;}
   if(a.born!=b.born&&first_new<0)first_new=t;
 }
};
int main(){
  cin>>stop;obs.resize(stop+1);for(int& x:pitch)cin>>x;
  int t,e;while(cin>>t>>e)obs[t].set(e);
  Model models[]={Model(0),Model(1),Model(2)};
  string label[]={"flat","birth","latest"};
  Pair pairs[3][3];
  for(int t=1;t<=stop;t++){
    for(auto& m:models)m.tick(t);
    for(int j=1;j<3;j++)for(int i=0;i<j;i++)pairs[i][j].compare(models[i],models[j],t);
  }
  ofstream stats("piano30.csv"),comparison("piano_pairs.csv");
  stats<<"mode,births,birth_ticks,expiries,last_birth,max_g,end_g,end_f,max_queue,end_queue,triangles,rejected,due,due_used,used_edges,scheduled,max_singletons,max_pivots,multi_writes,tail_births,tail_due,tail_due_used\n";
  comparison<<"left,right,shared_W,changed_W_ticks,changed_G_ticks,changed_F_ticks,first_W,first_G,first_F,first_birth\n";
  for(int j=0;j<3;j++){
    auto s=models[j].st;
    stats<<label[j]<<','<<s.births<<','<<s.times<<','<<s.expires<<','<<s.last<<','<<s.maxg<<','<<s.g<<','<<s.f<<','<<s.maxq<<','<<s.q<<','<<s.tri<<','<<s.skipped<<','<<s.fired<<','<<s.read_due<<','<<s.used<<','<<s.accepted<<','<<s.maxs<<','<<s.maxp<<','<<s.multi<<','<<s.tail_births<<','<<s.tail_due<<','<<s.tail_read<<'\n';
    for(int i=0;i<j;i++){
      Pair p=pairs[i][j];
      comparison<<label[i]<<','<<label[j]<<','<<p.common<<','<<p.diff_w<<','<<p.diff_g<<','<<p.diff_f<<','<<p.first_w<<','<<p.first_g<<','<<p.first_f<<','<<p.first_new<<'\n';
    }
  }
  auto fork=models[1].first;
  assert(fork.t==1450&&fork.check==1624);
  Model a(1),b(1);Pair z;
  ofstream f("piano_fork.csv");
  f<<"born,from,to,via_x,via_y,first_W,a,b,c,allowed_x,allowed_y,first_F,first_G,first_birth,until\n";
  int until=min(stop,fork.check+768);
  vector<string> lines;
  ofstream changes("piano_changes.csv");
  changes<<"kind,tick,from,to,x,y\n";
  for(int t=1;t<=until;t++){
    if(t<=fork.check){
       assert(a.stored==b.stored&&a.expiry==b.expiry&&a.alarms==b.alarms);
       for(int j=0;j<E;j++)if(j!=fork.e)assert(a.via[j]==b.via[j]);
    }
    auto ga=a.stored,gb=b.stored;
    a.tick(t,fork);
    auto alt=fork;swap(alt.x,alt.y);b.tick(t,alt);
    z.compare(a,b,t);
    auto report=[&](string kind,Flags x,Flags y){
      for(int e=0;e<E;e++)if(x[e]!=y[e])
         changes<<kind<<','<<t<<','<<pitch[e/N]<<','<<pitch[e%N]<<','<<x[e]<<','<<y[e]<<'\n';
    };
    if(t==z.first_f)report("active",a.active,b.active);
    if(t==z.first_g)report("stored",a.stored,b.stored);
    if(t==z.first_new)report("birth",a.born,b.born);
    if(t==fork.t){
       Bits mask=0;
       for(int j=0;j<N;j++)if(a.witnesses[(fork.e/N)*N+j]&bit(fork.e%N))mask|=bit(j);
       assert(mask==(bit(fork.x)|bit(fork.y)));
       assert(ga==gb&&!ga[fork.e]&&a.stored[fork.e]&&b.stored[fork.e]);
    }
    if(z.first_w==t){
      assert(t==fork.check);
      for(int j=0;j<E;j++)for(Bits m=a.witnesses[j]^b.witnesses[j];m;m&=m-1){
        int c=__builtin_ctzll(m);
        string line;
        for(int v:{fork.t,pitch[fork.e/N],pitch[fork.e%N],pitch[fork.x],pitch[fork.y],t,pitch[j/N],pitch[j%N],pitch[c],int(bool(a.witnesses[j]&bit(c))),int(bool(b.witnesses[j]&bit(c)))})line+=to_string(v)+",";
        lines.push_back(line);
      }
    }
  }
  assert(z.first_w==fork.check&&z.first_f==1624&&z.first_g==1775&&z.first_new==1819);
  for(auto& line:lines)f<<line<<z.first_f<<','<<z.first_g<<','<<z.first_new<<','<<until<<'\n';
}
