#include "../061/audit.hpp"
constexpr int N=6;
const B Y=32;
bool equalG(const Graph&a,const Graph&b){return !memcmp(&a,&b,sizeof a);}
bool quiet(const Graph&g,int a){return (g.g[a]&~g.f[a]&Y);}
bool c(const Graph&g,int a){return g.derived[a]&g.longer[a]&Y;}
int maskC(const Graph&g){int r=0;for(int v=1;v<=4;v++)if(c(g,v))r|=1<<(v-1);return r;}
int pairC(int cell){return (1<<(cell%2))|(4<<(cell/2));}
struct Config{
 int m,phase,link;string law;char obs;
 Delta50 tick(Graph&g,const R&i)const{return step60(g,N,i,law,m);}
 int visible(int s,int prev)const{return obs=='Z'||(obs=='P'&&s==prev)?0:s;}
 R action(int s,int a)const{
    auto i=pulse(bit(a)|(phase&&s?bit(s):0));
    if(link&&s)i[s]|=bit(a);
    return i;
 }
 // bit 2*s+a in each truth table. No training update survives the probe.
 array<int,6> probe(const Graph&g,int prev)const{
    array<int,6> p{};
    for(int s=3;s<=4;s++){
     int v=visible(s,prev);auto h=g;
     if(phase!=1)tick(h,pulse(!phase&&v?bit(v):0));
     int longvote=(quiet(h,1)&&c(h,1))||(quiet(h,2)&&c(h,2));
     for(int a=1;a<=2;a++){
      auto b=h;int w=1<<(2*(s-3)+a-1);
      if(quiet(h,a)&&(!longvote||c(h,a)))p[0]|=w;
      tick(b,action(v,a));
      if(via(b,0,5))p[5]|=w;
      if(quiet(b,a)){
       assert(b.f[0]&bit(a));
       p[1]|=w;
       if(v&&(b.f[v]&bit(a)))p[2]|=w;
      }
      if(v&&(via(b,v,5)&bit(a)))p[3]|=w;
      if(v&&via(b,v,5))p[4]|=w;
     }
    }
    if(phase)assert((p[0]&3)==(p[0]>>2));
    if(phase&&!link)assert((p[1]&3)==(p[1]>>2));
    return p;
 }
};
struct Row{
 long n=0,S=0,A=0,early=0,earlyHit=0,late=0,gap=0,up=0,wrong=0,multi=0,two=0,sole=0,held=0,both=0,old=0,full=0,internal=0,nonempty=0,obs=0;
 int have=0,drop=0,hadOld=0,first=0,bothFirst=0;
 long eligible=0,exclusive=0,bothRescue=0;
 long risk=0,missRisk=0,choice=0,yes=0,bad=0;
 long hist[6][16]{};
};
const char *names[]={"vote","hub10","source10","sourceXOR","sourceOR","hubOR"};
int runWorld(int argc,char**argv){
 int m=atoi(argv[1]);string law=argv[2];int K=24;
 string root="tmp/"+to_string(m)+law;
 ofstream out(root+".row"),d(root+".dist"),witness(root+".example");
 set<tuple<int,int,int,int>> seen;
 vector<array<int,64>> order(K);
 for(int seed=0;seed<K;seed++){
  mt19937 rng(45100+seed);
  for(int k=0;k<64;k+=4){
   auto p=order[seed].begin()+k;iota(p,p+4,0);
   for(int j=3;j>0;j--)swap(p[j],p[rng()%(j+1)]);
  }
 }
 for(int ph:{0,1,2})for(int link:{0,1})for(char obs:string("HPNZ"))for(int delay:{0,1,4,16})for(int drift:{3,1,2}){
  if(delay==0&&obs=='H')continue; // without an internal wait, N already gives the same writes
  Config q{m,ph,link,law,obs};
  string key=to_string(m)+","+law+","+to_string(ph)+","+to_string(link)+","+obs+","+to_string(delay)+","+to_string(drift);
  Row r[2]{};
  for(int seed=0;seed<K;seed++){
   int streak[6]{},best[6]{},when[6]{},stable[6]{};Graph g;int prev=0;bool old=false,fallen=false,first=false,bothFirst=false;
   for(int t=0;t<64;t++){
    auto &z=r[t/32];z.n++;
    int target=t<32?3:drift;
    int j=order[seed][t],s=3+j/2,a=1+j%2,v=q.visible(s,prev);bool y=j==target;
    int need=pairC(target),unique=pairC(3)&~need;
    int mask=maskC(g);
    if(t==32){old=mask&unique;z.hadOld+=old;z.have+=!!(mask&(need&~pairC(3)));}
    auto p=q.probe(g,prev);
    for(int k=0;k<6;k++){
     z.hist[k][p[k]]++;
     if(t>=32){
       if(p[k]==(1<<target)){
         if(!when[k])when[k]=t-31;
         best[k]=max(best[k],++streak[k]);
         if(streak[k]==4&&!stable[k])stable[k]=t-34;
       }else streak[k]=0;
     }
     if(t<32&&obs=='N'&&delay==1&&((p[k]==8)||(k==0&&p[k]==9))&&seen.emplace(ph,link,k,p[k]).second){
      witness<<key<<','<<names[k]<<','<<p[k]<<','<<seed<<','<<t<<',';
      for(int h=0;h<t;h++)witness<<order[seed][h];witness<<'\n';
     }
    }
    auto apply=[&](const R&i,int stage){
      z.internal++;z.nonempty+=!!touches57(i,N);
      auto d=q.tick(g,i);
      for(int b=1;b<=4;b++){
       if(d.demote[b]&Y){
        if(stage==0)z.S++;
        if(stage==1){z.A++;if(b==a){z.early++;z.earlyHit+=y;}}
        if(stage==2)z.late++;
        if(stage==3)z.gap++;
       }
       if(d.promote[b]&Y){z.up++;z.wrong+=!(need&int(bit(b-1)));}
      }
      if(t>=32&&old&&!fallen&&!(maskC(g)&unique)){z.drop+=t-31;fallen=true;}
    };
    if(ph!=1)apply(pulse(!ph&&v?bit(v):0),0);
    bool risk=c(g,a)&&quiet(g,a);
    z.risk+=risk;
    int pair=(p[0]>>(2*(s-3)))&3;
    z.choice+=pair==(1<<(a-1));
    apply(q.action(v,a),1);
    z.missRisk+=risk&&!c(g,a);
    assert(bool(p[1]&(1<<j))==quiet(g,a));
    if(y){
      z.yes+=quiet(g,a);z.bad+=!quiet(g,a);
      B path=via(g,0,5);z.multi+=pc(path)>1;z.sole+=pc(path)==1;
      bool dual=quiet(g,a)&&quiet(g,s)&&bool(g.f[0]&bit(s));
      z.two+=dual;
      if(dual&&!c(g,a)&&!c(g,s)){
       z.eligible++;
       bool pairOnly=path==(bit(s)|bit(a));
       z.exclusive+=pairOnly;
       auto both=g;auto d=q.tick(both,pulse(Y));
       assert(!(d.promote[a]&Y)&&!(d.promote[s]&Y));
       int ok=0;
       for(int b:{s,a}){
         auto h=g;h.f[b]|=Y;auto single=q.tick(h,pulse(Y));ok+=!!(single.promote[b==s?a:s]&Y);
       }
       assert(ok==2*pairOnly);z.bothRescue+=ok==2;
      }
    }
    apply(pulse(y?Y:0),2);
    int mc=maskC(g);
    z.held+=!!(mc&need);z.both+=(mc&need)==need;z.old+=!!(mc&unique);
    if(t>=32&&unique){
      if(!first&&(mc&(need&~pairC(3)))){z.first+=t-31;first=true;}
      if(!bothFirst&&((mc&need)==need)&&!(mc&unique)){z.bothFirst+=t-31;bothFirst=true;}
    }
    int sz=0;for(int b=0;b<N;b++)sz+=pc(g.g[b]);z.full+=sz==N*(N-1);
    z.obs+=1+(obs!='Z')+(obs=='H'||obs=='P'?delay:0);
    for(int l=0;l<delay;l++)apply(pulse(obs=='H'?bit(s):0),3);
    prev=s;
    if(t==63){out<<key<<','<<seed<<','<<old<<','<<fallen<<','<<first<<','<<bothFirst<<','<<maskC(g);for(int i=0;i<6;i++)out<<','<<when[i]<<','<<best[i]<<','<<stable[i];out<<'\n';}
   }
  }
  for(int i=0;i<2;i++){
   auto&z=r[i];d<<key<<','<<i;
   for(auto x:{z.n,z.S,z.A,z.early,z.earlyHit,z.late,z.gap,z.up,z.wrong,z.multi,z.two,z.sole,z.held,z.both,z.old,z.full,z.internal,z.nonempty,z.obs})d<<','<<x;
   d<<','<<z.hadOld<<','<<z.drop<<','<<z.have<<','<<z.first<<','<<z.bothFirst;
   d<<','<<z.risk<<','<<z.missRisk<<','<<z.choice<<','<<z.yes<<','<<z.bad<<','<<z.eligible<<','<<z.exclusive<<','<<z.bothRescue;for(auto&row:z.hist)for(auto x:row)d<<','<<x;
   d<<'\n';
  }
 }
 return 0;
}
#ifndef NO_MAIN
int main(int argc,char**argv){return runWorld(argc,argv);}
#endif
