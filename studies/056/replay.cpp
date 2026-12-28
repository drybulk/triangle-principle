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
 Graph g;
 long up=0,down=0,inert=0,ac=0,drop=0,res=0,reads=0,ct=0,cnt=0,cwin=0,any=0,nt=0,pos=0,all=0,late=0,opp=0,used=0,unique=0,maxG=0;
};
struct Trace{
 long events=0,via=0,exact=0,sole=0,exactSole=0,ticks=0,full=0,allSole=0;
 void add(int hits,int h,int e,int s,int x){
    events+=hits;via+=h;exact+=e;sole+=s;exactSole+=x;ticks+=hits==4;full+=e==4;allSole+=x==4;
 }
 void dump(ostream&o,string kind){o<<kind<<','<<events<<','<<via<<','<<exact<<','<<sole<<','<<exactSole<<','<<ticks<<','<<full<<','<<allSole<<'\n';}
};
int main(int argc,char**argv){
 assert(argc==3);
 string arm=argv[1],seed=argv[2],id=arm+"-"+seed;
 ifstream in("../054/tier/raw/"+id+".csv");
 ofstream r("tmp/"+id),log("tmp/"+id+".events");
 bool focus=id=="cueConfirm-3";
 ofstream pu,br;
 if(id=="missConfirm-5")pu.open("pivots.csv");
 if(focus)br.open("broadcast.csv");
 Trace t1,t2,t3;
 ofstream detail,sig("tmp/"+id+".support");
 if(focus){detail.open("direction.csv");detail<<"sample,firstL,firstActive,secondActive,pivotCount,count\n";}
 long dist[3][2][2][2][40]{};
 int memory[5]{},birthCode[5]{};
 int last[5]{},born[5]{};
 Run state[3][3]{};
 string line;getline(in,line);
 for(int t=0;t<36000;t++){
  assert(getline(in,line));stringstream ss(line);string v[28];for(auto&x:v)assert(getline(ss,x,','));
  B mask=stoull(v[14]);int tie=stoi(v[15]),real=stoi(v[16]);
  bool opportunity=v[1].empty()&&(v[3]=="eat"||v[3]=="pick");
  for(int enc=0;enc<3;enc++)for(int multi=0;multi<3;multi++){
   auto &z=state[enc][multi];auto&g=z.g;
   bool base=!enc&&!multi;
   long u=z.up,d=z.down;
   for(int h=0;h<2;h++){
    B x=h?bit(real):mask;R i{};i[0]=x;if(enc!=1){EACH(b,x)i[b]=1;}
    if(base&&!h&&t==35802&&id=="missConfirm-5"){
     pu<<"pivot,outL,backL,outF,backF,toMinusF,toMinusC\n";
     EACH(j,piv(g,0,6))pu<<j<<','<<L(g,0,j)<<','<<L(g,j,0)<<','<<!!(g.f[0]&bit(j))<<','<<!!(g.f[j]&1)<<','<<!!(g.f[j]&64)<<','<<!!(g.longer[j]&64)<<'\n';
    }
    if(!h&&(mask&96)){
     int k=mask&32?5:6;
     B p=piv(g,0,k);
     for(int j=1;j<=4;j++)sig<<arm<<','<<seed<<','<<enc<<','<<multi<<','<<t<<','<<j<<','<<k<<','<<!!(g.g[0]&bit(j))<<','<<!!(g.f[0]&bit(j))<<','<<!!(g.g[j]&bit(k))<<','<<!!(g.f[j]&bit(k))<<','<<!!(p&bit(j))<<','<<pc(p)<<'\n';
    }
    auto old=g;
    auto delta=step56(g,n,i,arm,multi,true,true,multi==2);
    for(int j=0;j<n;j++){
     z.up+=pc(delta.promote[j]);z.down+=pc(delta.demote[j]);
     if(enc==2){ // direct D->L at the shared hub becomes ordinary O
      B clear=g.longer[j]&~g.derived[j]&(j?B(1):~B(0));
      assert(!(clear&~i[j])); g.longer[j]&=~clear;
      EACH(k,clear)g.life[j][k]=8;
     }
     if(j>=1&&j<=4){
      B a=delta.promote[j]&96,b=delta.demote[j]&96;
      z.ac+=pc(a);z.drop+=pc(b);
      if(a||b)log<<arm<<','<<seed<<','<<enc<<','<<multi<<','<<t<<','<<h<<','<<j<<','<<a<<','<<b<<'\n';
     }
    }
    if(focus&&base){
     int fired[4]{},origin[4]{},birth[4]{};
     for(int j=1;j<=4;j++){
      if(g.f[j]&32){
       B p=piv(old,j,5);assert(p);
       int code=((8*int(L(old,j,0))+4*int(bool(old.f[j]&1))+2*int(bool(old.f[0]&32))+int(bool(p&1)))*40+pc(p));
       memory[j]=code;if(!(old.g[j]&32))birthCode[j]=code;
       int tag=!(p&1)?1:(L(old,j,0)&&(old.f[0]&32)?4:2)+(p==1);
       last[j]=tag;if(!(old.g[j]&32))born[j]=tag;
       if(h&&t>=21606)fired[j-1]=tag;
      }
      if(!h&&(g.g[j]&~g.f[j]&32)){origin[j-1]=last[j];birth[j-1]=born[j];assert(born[j]);}
     }
     auto add=[](Trace&q,int *a){int hits=0,H=0,E=0,S=0,X=0;for(int j=0;j<4;j++){int y=a[j];hits+=!!y;H+=y>=2;E+=y>=4;S+=y==3||y==5;X+=y==5;}q.add(hits,H,E,S,X);};
     for(int j=1;j<=4;j++)for(int sample=0;sample<3;sample++){
       if(!(sample?origin[j-1]:fired[j-1]))continue;
       int code=sample==2?birthCode[j]:memory[j],l=code/40;
       if(l&1)dist[sample][l>>3][l>>2&1][l>>1&1][code%40]++;
     }
     add(t1,fired);add(t2,origin);add(t3,birth);
    }
    if(h)continue;
    int p=0,m=0,c=0,k=0,best=-2,low=2,num=0,raw=0,G=0;
    for(int j=0;j<n;j++)G+=pc(g.g[j]);
    z.maxG=max(z.maxG,long(G));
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
 }
 if(focus){
  br<<"sample,edges,via0,viaQuietLActiveSignal,sole0,soleExact,all4ticks,all4exact,all4soleExact\n";
  for(int a=0;a<3;a++)for(int l:{0,1})for(int b:{0,1})for(int c:{0,1})for(int k=1;k<40;k++)if(long q=dist[a][l][b][c][k])detail<<a<<','<<l<<','<<b<<','<<c<<','<<k<<','<<q<<'\n';
  t1.dump(br,"firedAfter21606");t2.dump(br,"preLatest");t3.dump(br,"preBirth");
 }
 for(int enc=0;enc<3;enc++)for(int multi=0;multi<3;multi++){
  auto&z=state[enc][multi];r<<arm<<','<<seed<<','<<enc<<','<<multi;
  for(auto a:{z.up,z.down,z.inert,z.ac,z.drop,z.res,z.reads,z.ct,z.cnt,z.cwin,z.any,z.nt,z.unique,z.pos,z.all,z.late,z.opp,z.used,z.maxG})r<<','<<a;
  r<<'\n';
 }
}
