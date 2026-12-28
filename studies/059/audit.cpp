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
int pc(B b){return __builtin_popcountll(b);}
#include <map>
struct Run{Graph g,prior;R i{};long residence=0,read=0,up=0,down=0,hit=0,err=0,used=0,G=0;};
int main(int argc,char**argv){
 string arm=argv[1],seed=argv[2],id=arm+"-"+seed;int mode=stoi(argv[3]);string out="tmp/"+to_string(mode)+"-"+id;
 ofstream causes(out+".origin"),probe(out+".test"),diag(out+".diag"),run(out+".run"),event(out+".ev");
 map<int,B> opp;string line;
 ifstream post("../058/post/post.csv");getline(post,line);
 while(getline(post,line)){
  stringstream s(line);string v[8];for(auto &x:v)getline(s,x,',');
  if(v[0]==arm&&v[1]==seed&&v[2]=="0"){
   int p=stoi(v[6]),m=stoi(v[7]);B x=0;for(int j=0;j<4;j++)if((p^m)&bit(j))x|=bit(31+2*j+((p>>j)&1));opp[stoi(v[4])]=x;
  }
 }
 Run tracks[9]{};Graph ref;int prev=0;bool food=false,seen=false;
 ifstream in("../054/tier/raw/"+id+".csv");getline(in,line);
 for(int t=0;t<36000;t++){
  assert(getline(in,line));stringstream s(line);string v[25];for(auto&x:v)assert(getline(s,x,','));
  B x=stoull(v[14]);int act=stoi(v[16]);if(x&32)assert(prev==4&&food);
  for(int c:{0,1,5,7,8}){
   auto &r=tracks[c];auto&g=r.g;
   auto report=[&](string kind,const Graph&q,const Graph&old,const R&i){
    if(!mode){
     B w=piv(old,4,5);
     causes<<arm<<','<<seed<<','<<c<<','<<t<<','<<kind<<','<<!!(old.g[4]&32)<<','<<!!(old.f[4]&32)<<','<<w<<','<<!!(q.g[4]&32)<<','<<!!(q.f[4]&32)<<','<<!!(q.f[0]&16)<<','<<!!(i[0]&16)<<','<<!!(q.f[4]&32&&!(old.g[4]&32))<<','<<!!(q.f[4]&32&&(old.g[4]&32))<<'\n';
    }
    B ps=piv(q,0,5);B groups[6]={};
    EACH(b,ps){
     bool ten=q.f[0]&bit(b);int u=ten?0:b,w=ten?b:5;
     bool ext=i[u]&bit(w),internal=piv(old,u,w);
     assert(ext||internal);
     int z=(ten?0:3)+(ext?int(internal):2);groups[z]|=bit(b);
    }
    diag<<arm<<','<<seed<<','<<mode<<','<<c<<','<<t<<','<<kind<<','<<prev<<','<<pc(ps);
    for(auto k:groups)diag<<','<<pc(k);
    for(auto k:groups)diag<<','<<k;
    diag<<','<<!!(q.g[4]&32)<<','<<!!(q.f[4]&32)<<','<<!!(q.f[0]&16)<<','<<!!(ps&16)<<','<<!!(i[0]&16)<<','<<!!piv(old,0,4)<<','<<piv(old,4,5)<<','<<!!(q.longer[4]&32)<<'\n';
   };
   if(seen&&(x&32)){
    report("repeat",g,r.prior,r.i);
    // Single preceding action intervention with identical observed outcome.
    R outcome{};outcome[0]=x;EACH(b,x)outcome[b]=1;
    for(int a=0;a<=4;a++){
     Graph h=r.prior;R j{};if(a){j[0]=bit(a);j[a]=1;}
     step59(h,39,j,arm,c,mode);
     if(a==prev)assert(!memcmp(&h,&g,sizeof g));
     auto d=step59(h,39,outcome,arm,c,mode);int flags=0;
     for(int b=1;b<=4;b++)if(d.promote[b]&32)flags|=bit(b);
     probe<<arm<<','<<seed<<','<<mode<<','<<c<<','<<t<<','<<a<<','<<flags<<'\n';
    }
   }
   if(opp.count(t)){
    report("before",g,r.prior,r.i);
    auto y=(x&(bit(31)-1)&~B(96))|opp[t];auto h=g;
    R i{};i[0]=y;EACH(b,y)i[b]=1;step59(h,39,i,arm,c,mode);
    if(!y&&c>=5)report("held",h,r.prior,r.i);else report("query",h,g,i);
   }
   for(B m:{x,bit(act)}){
    R i{};i[0]=m;EACH(b,m)i[b]=1;if(m||c<5){r.prior=g;r.i=i;}
    auto d=step59(g,39,i,arm,c,mode,&r.used);
    if(m==x&&(g.longer[4]&32)){r.residence++;r.read+=!(g.f[4]&32);}
    if(!mode&&!c){step52(ref,39,i,arm);assert(!memcmp(&ref,&g,sizeof g));}
    for(int a=0;a<39;a++){
     if(m==x)r.G+=pc(g.g[a]);
     r.up+=pc(d.promote[a]);r.down+=pc(d.demote[a]);
     if(a>0&&a<=4&&(d.promote[a]&32)){
      assert(m==x&&(x&32));bool ok=a==prev;
      r.hit+=ok;r.err+=!ok;
      event<<arm<<','<<seed<<','<<mode<<','<<c<<','<<t<<','<<prev<<','<<a<<','<<food<<'\n';
     }
    }
   }
   if(!mode&&!c){int G=0,F=0;for(int j=0;j<39;j++){G+=pc(g.g[j]);F+=pc(g.f[j]);}assert(G==stoi(v[23])&&F==stoi(v[24]));}
  }
  seen|=bool(x&32);food=!v[11].empty();prev=act;
 }
 for(int c:{0,1,5,7,8}){auto&r=tracks[c];run<<arm<<','<<seed<<','<<mode<<','<<c<<','<<r.up<<','<<r.down<<','<<r.hit<<','<<r.err<<','<<r.used<<','<<r.G<<','<<r.residence<<','<<r.read<<'\n';}
}
