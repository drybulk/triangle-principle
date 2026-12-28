#include "policy.hpp"
#include <fstream>
#include <sstream>
#include <cassert>
#include <cstring>
#include <algorithm>
using namespace std;
constexpr int n=39;
B piv(const Graph&g,int a,int c){
 B v=0;
 EACH(b,g.g[a])if((g.g[b]&bit(c))&&(bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(c))))v|=bit(b);
 return v;
}
bool L(const Graph&g,int a,int b){return g.longer[a]&~g.derived[a]&bit(b);}
int pc(B x){return __builtin_popcountll(x);}
struct Run{
 Graph g;long paused,ageing,pausedBeats,births,deaths,born=-1,died=-1,Gsum,maxAge,empty,emptyNew,emptyF,emptyChanged,nonemptyNew,incidentBlocked;
 long up=0,down=0,inert=0,ac=0,drop=0,res=0,reads=0,ct=0,cnt=0,cwin=0,any=0,nt=0,pos=0,all=0,late=0,opp=0,used=0,unique=0,maxG=0;
};
int main(int argc,char**argv){
 assert(argc==3);
 string arm=argv[1],seed=argv[2],id=arm+"-"+seed;
 ifstream in("../054/tier/raw/"+id+".csv");
 ofstream r("tmp/"+id),log("tmp/"+id+".events");
 bool focus=id=="cueConfirm-3";
 ofstream sig("tmp/"+id+".support");
 Run state[10]{};Graph ref;int prev=0,last=-1;bool ate=false;
 string line;getline(in,line);
 for(int t=0;t<36000;t++){
  assert(getline(in,line));stringstream ss(line);string v[28];for(auto&x:v)assert(getline(ss,x,','));
  B mask=stoull(v[14]);int tie=stoi(v[15]),real=stoi(v[16]);
  bool opportunity=v[1].empty()&&(v[3]=="eat"||v[3]=="pick");
  if(mask&32)assert(prev==4&&ate);
  for(int clock=0;clock<10;clock++){
   auto &z=state[clock];auto&g=z.g;bool base=!clock;
   long u=z.up,d=z.down;
   for(int h=0;h<2;h++){
    B x=h?bit(real):mask;R i{};i[0]=x;EACH(b,x)i[b]=1;
    if(!h&&(mask&96)){
     int k=mask&32?5:6;
     B p=piv(g,0,k);
     for(int j=1;j<=4;j++)sig<<arm<<','<<seed<<','<<clock<<','<<t<<','<<j<<','<<k<<','<<!!(g.g[0]&bit(j))<<','<<!!(g.f[0]&bit(j))<<','<<!!(g.g[j]&bit(k))<<','<<!!(g.f[j]&bit(k))<<','<<!!(p&bit(j))<<','<<pc(p)<<','<<prev<<','<<last<<','<<int(g.life[j][k])<<','<<z.born<<','<<z.died<<','<<z.births<<','<<z.deaths<<'\n';
    }
    auto old=g;
    auto delta=step58(g,n,i,arm,clock);
    if(base){step52(ref,n,i,arm);assert(!memcmp(&ref,&g,sizeof g));}
    if(!(old.g[4]&32)&&(g.g[4]&32)){z.born=2*t+h;z.births++;}
    if((old.g[4]&32)&&!(g.g[4]&32)){z.died=2*t+h;z.deaths++;}
    if(g.g[4]&32)z.maxAge=max(z.maxAge,2*t+h-z.born+1);
    B seen=x|(x?1:0);bool held=false;
    if(!x){
      z.empty++;
      z.emptyChanged+=!!memcmp(&old,&g,sizeof g);
      if(clock>=5)assert(!memcmp(&old,&g,sizeof g));
    }
    int cls=clock==4?(x?0:1):clock<4?clock:clock==9?3:clock-5;
    for(int j=0;j<n;j++){
     long fresh=pc(g.g[j]&~old.g[j]&~i[j]);
     if(x)z.nonemptyNew+=fresh;
     else {z.emptyNew+=fresh;if(clock<5)z.emptyF+=pc(g.f[j]);}
     bool src=seen&bit(j);
     B due=!x&&clock>=5?0:cls==0?~B(0):cls==1?seen:cls==2?(src?~B(0):0):(src?~B(0):seen);
     if(clock==9&&x&&!src){
       assert(!(((old.g[j]^g.g[j])|(old.f[j]^g.f[j])|(old.derived[j]^g.derived[j])|(old.longer[j]^g.longer[j]))&~seen));
       z.incidentBlocked+=pc(old.g[j]&~seen);
     }
     B shortOld=old.g[j]&~(old.longer[j]|i[j]|delta.promote[j]);
     z.paused+=pc(shortOld&~due);z.ageing+=pc(shortOld&due);held|=!!(shortOld&~due);
     z.up+=pc(delta.promote[j]);z.down+=pc(delta.demote[j]);
     if(j>=1&&j<=4){
      B a=delta.promote[j]&96,b=delta.demote[j]&96;
      z.ac+=pc(a);z.drop+=pc(b);
      if(a||b)log<<arm<<','<<seed<<','<<clock<<','<<t<<','<<h<<','<<j<<','<<a<<','<<b<<'\n';
     }
    }
    z.pausedBeats+=held;
    if(h)continue;
    int p=0,m=0,c=0,k=0,best=-2,low=2,num=0,raw=0,G=0;
    for(int j=0;j<n;j++)G+=pc(g.g[j]);
    z.Gsum+=G;z.maxG=max(z.maxG,long(G));
    for(int j=1;j<=4;j++){
     B s=g.g[j]&~g.f[j]&96;
     assert(!(g.longer[j]&~g.derived[j]&96));
     if(s&32)p|=1<<(j-1);
     if(s&64)m|=1<<(j-1);
     raw|=int(s>>5)<<(2*(j-1));
     c|=int((s&g.longer[j])>>5)<<(2*(j-1));
     z.res+=pc(g.longer[j]&96);
    }
    auto choose=[&](int votes){
     best=-2;low=2;num=0;
     for(int j=0;j<4;j++){int a=(tie+j)%4,b=(votes>>(2*a))&3,s=(b&1)-(b>>1);low=min(low,s);
      if(s>best){best=s;k=a;num=1;}else if(s==best)num++;
     }return k;
    };
    int noC=choose(raw&~c);choose(c?c:raw);
    z.reads+=pc(c);z.ct+=!!c;z.cnt+=c&&best!=low;z.cwin+=c&&k!=noC;
    z.any+=!!raw;z.nt+=best!=low;z.unique+=num==1;z.pos+=!!p;z.all+=p==15;
    z.late+=focus&&t>=21606&&best!=low;
    z.opp+=opportunity;z.used+=opportunity&&k==3;
   }
   z.inert+=z.up==u&&z.down==d;
   if(base){int G=0,F=0;for(int j=0;j<n;j++){G+=pc(g.g[j]);F+=pc(g.f[j]);}assert(G==stoi(v[23])&&F==stoi(v[24]));}
  }
  if(mask&32)last=t;prev=real;ate=!v[11].empty();
 }
 for(int clock=0;clock<10;clock++){
  auto&z=state[clock];r<<arm<<','<<seed<<','<<clock;
  for(auto a:{z.up,z.down,z.inert,z.ac,z.drop,z.res,z.reads,z.ct,z.cnt,z.cwin,z.any,z.nt,z.unique,z.pos,z.all,z.late,z.opp,z.used,z.maxG,z.paused,z.ageing,z.pausedBeats,z.births,z.deaths,z.born,z.died,z.Gsum,z.maxAge,z.empty,z.emptyNew,z.emptyF,z.emptyChanged,z.nonemptyNew,z.incidentBlocked})r<<','<<a;
  r<<'\n';
 }
}
