// All times after the fork are integers in quarters of study 28's time unit.
// Include study 28 verbatim for the score, edge delays, and starting state.
#define main old_main
#include "../028/clock.cpp"
#undef main
using Count=uint64_t;
constexpr Count LIMIT=1000000000000ULL;
Count plus_count(Count a,Count b){return min(LIMIT,a+b);}
enum Policy {First,Last,All};
struct World{
 int n,rule,k,policy,target,only,now=0;
 bool frozen=false,collapse=false;
 int death[N]={},lag[N]={};
 // bit i marks an event due i quarters after current time
 unsigned slots[N]={};
 Count count[N][6]={};
 long long births=0,expires=0,tail=0,posts=0,witnesses=0;
 int ng=0,nf=0,peak=0,first_limit=-1,dead=-1,last_birth=-1;
 Count queued=0,high=0;
 World(const Engine& a,Policy p,int e,int one):n(a.n),rule(a.rule),k(a.k*4),policy(p),target(e),only(one){
   auto copy=a;
   for(int j=0;j<n*n;j++){
     lag[j]=lround(4*copy.delay(j));
     if(a.death[j]){death[j]=lround(4*(a.death[j]-a.t));ng++;}
     if(a.alarm[j]){
       int s=lround(4*(a.alarm[j]-a.t));assert(s>0&&s<=5);
       slots[j]=1u<<s;count[j][s]=1;nf++;queued++;
     }
   }
   high=queued;peak=ng;if(!nf)dead=0;
 }
 // Exact state for future G,F and W, ignoring positive multiplicities only.
 string key()const{
   string out;
   for(int e=0;e<n*n;e++)if(death[e]){
     out+=char(e/256);out+=char(e%256);
     out+=char(frozen?1:death[e]-now);out+=char(slots[e]);
   }
   return out;
 }
 void tick(int until, Batch* ws=nullptr,ostream* trace=nullptr){
   ++now;
   bitset<N> used;
   Count made[N]={};
   bool has_due=false;
   int paths=0,reads=0;
   for(int e=0;e<n*n;e++)if(slots[e]&2){
     has_due=true;
     int a=e/n,b=e%n;
     auto emit=[&](int x,int y,int z){
       if(x==z)return;
       witnesses++;
       if(ws)ws->push_back((x*n+y)*n+z);
       used[x*n+y]=used[y*n+z]=true;
       int h=x*n+z;
       paths+=h==target;reads+=e==target;
       made[h]=plus_count(made[h],count[e][1]);
     };
     for(int c=0;c<n;c++){
       if(death[b*n+c]&&(rule==5||!slots[b*n+c]))emit(a,b,c);
       if(rule==3&&death[c*n+a]&&!slots[c*n+a])emit(c,a,b);
     }
   }
   if(ws){
     if(has_due)ws->push_back(-1); // preserve even batches with zero witnesses
     sort(ws->begin(),ws->end());
   }
   Count fired=target<0?0:count[target][1];
   nf=0;queued=0;
   for(int e=0;e<n*n;e++){
     if(slots[e]){
       slots[e]>>=1;slots[e]&=~1u;
       for(int s=1;s<5;s++)count[e][s]=count[e][s+1];
       count[e][5]=0;
     }
     if(made[e]&&!(rule==3&&used[e])){
       if(!death[e]){births++;last_birth=now;tail+=now>until-512;ng++;}
       death[e]=now+k;
       int mode=(!only||e==target)?policy:First;
       if(slots[e]){
         posts++;
         if(mode==Last){slots[e]=0;fill(count[e],count[e]+6,0);}
       }
       if(!slots[e]||mode==All){
         int d=lag[e];
         assert(!count[e][d]);
         slots[e]|=1u<<d;
         count[e][d]=mode==All&&!collapse?made[e]:1;
       }
     }else if(!frozen&&death[e]==now){
       assert(!slots[e]);death[e]=0;ng--;expires++;
     }
     if(slots[e]){
       nf++;
       for(int j=1;j<=5;j++)queued=plus_count(queued,count[e][j]);
     }
   }
   peak=max(peak,ng);high=max(high,queued);
   if(queued==LIMIT&&first_limit<0)first_limit=now;
   if(!nf&&dead<0)dead=now;
   if(trace&&target>=0)*trace<<now<<","<<paths<<","<<made[target]<<","<<fired<<","<<reads<<","<<slots[target]<<","<<ng<<","<<nf<<","<<queued<<"\n";
 }
};
int minimal(const vector<Batch>& v){
 int n=v.size();
 for(int j=1;j<=n;j++)if(n%j==0&&equal(v.begin()+j,v.end(),v.begin()))return j;
 return 0;
}
struct Gate{int entry=-1,span=-1,batches=-1,wp=-1,wt=-1,shift=-1,changed=-1,starved=-1;};
Gate gate(World a,int budget){
 map<string,int> seen;
 for(int i=0;i<=budget;i++){
   if(!a.nf)return {0,0,0,0,0,0,0,0};
   auto [it,fresh]=seen.emplace(a.key(),a.now);
   if(!fresh){
     Gate g;g.entry=it->second;g.span=a.now-g.entry;
     vector<Batch> slots,batches;
     bitset<N> continuous,fired;for(int e=0;e<a.n*a.n;e++)continuous.set(e);
     auto first=a;
     g.changed=0;
     for(int t=0;t<g.span;t++){
       for(int e=0;e<a.n*a.n;e++){
         if(!a.slots[e])continuous.reset(e);
         if(a.slots[e]&2)fired.set(e);
       }
       Batch v;a.tick(0,&v);
       if(!v.empty()){v.erase(v.begin());batches.push_back(v);}
       slots.push_back(move(v));
       for(int e=0;e<a.n*a.n;e++)
         if(bool(a.death[e])!=bool(first.death[e])||bool(a.slots[e])!=bool(first.slots[e])){g.changed++;break;}
     }
     assert(a.key()==first.key());
     g.starved=(continuous&~fired).count();
     g.batches=batches.size();g.wp=minimal(batches);g.wt=minimal(slots);
     g.shift=0;
     for(int i=0;i<g.span;i++)g.shift+=slots[i]!=slots[(i+15)%g.span];
     return g;
   }
   a.tick(0);
 }
 return {};
}
#ifndef ORBIT29
int main(int argc,char**argv){
 int id,n,rule,seed,target,only,m,pre,horizon;
 string name;
 while(cin>>id>>n>>rule>>seed>>target>>only>>name>>pre>>horizon>>m){
   Input in;
   while(m--){
     double t;int l;cin>>t>>l;auto&v=in[t];
     while(l--){int a,b;cin>>a>>b;v.push_back(a*n+b);}
   }
   Engine a{};a.n=n;a.k=8;a.rule=rule;a.protect=rule==3;
   a.score(in);a.reset(name,seed);
   for(int j=0;j<pre;j++)a.step(a.t+.25);
   for(Policy p:{First,Last,All}){
     World b(a,p,target,only);
     auto g=gate(b,horizon);
     if(name=="sync")g.shift=-1;
     int freeze=-1,ft=-1;
     if(g.wp>2){
       World c=b;
       while(c.now<g.entry)c.tick(0);
       c.frozen=true;
       auto h=gate(c,2048);freeze=h.wp;ft=h.wt;
     }
     string key=to_string(id)+","+name+","+to_string(seed)+","+to_string(pre)+","+to_string(only)+","+to_string(p)+",";
     while(b.now<horizon){
       if(argc>1&&id==19&&seed==1&&b.now<160){cerr<<key;b.tick(horizon,nullptr,&cerr);}
       else b.tick(horizon);
     }
     cout<<key<<horizon<<","<<a.ng<<","<<a.nf<<","<<b.ng<<","<<b.nf<<","<<b.peak<<","<<b.births<<","<<b.expires<<","<<b.tail<<","<<b.last_birth<<","<<b.dead<<","<<b.posts<<","<<b.witnesses<<","<<b.queued<<","<<b.high<<","<<b.first_limit<<","<<g.entry<<","<<g.span<<","<<g.batches<<","<<g.wp<<","<<g.wt<<","<<g.shift<<","<<g.changed<<","<<g.starved<<","<<freeze<<","<<ft<<"\n";
   }
 }
}
#endif
