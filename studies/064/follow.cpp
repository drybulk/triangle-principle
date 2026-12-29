#include "../061/audit.hpp"
#include "policy.hpp"
int main(){
 ofstream l("life.csv"),p("premises.csv");
 l<<"mode,k,start,firstRead,drop,stage,input,sourceMask\n";
 p<<"mode,t,source,existing,longer,derived,expired,active\n";
 for(int m:{6,7}){
  auto xs=load("../061/raw/M"+to_string(m)+"absentConfirmON-"+(m==6?"4":"3")+".csv");
  Graph g;bool once=false;
  for(int t=0;t<36000;t++){
   auto [x,a,j]=xs[t];stepG(g,x,m);
   if(has(g)&&!once){
    once=true;
    for(int k=0;k<3;k++){
     Graph h=g;int first=-1;
     for(int u=t;u<36000&&has(h);u++){
      for(int stage=0;stage<2;stage++){
       if(u==t&&!stage)continue;
       if(stage&&first<0&&openC(h))first=u;
       auto mask=stage?bit(xs[u].a):xs[u].x;
       B src=0;
       for(int v=0;v<39;v++)if(v!=5&&(h.f[v]&16)&&openC(h)&&(!mask||(pulse(mask)[v]&&!(pulse(mask)[v]&32))))src|=bit(v);
       step64(h,39,pulse(mask),"missConfirm",10*k+m);
       if(!has(h)){assert(src);l<<m<<','<<k<<','<<t<<','<<first<<','<<u<<','<<stage<<','<<mask<<','<<src<<'\n';break;}
      }
     }
     assert(!has(h));
    }
   }
   auto pre=g;stepG(g,bit(a),m);
   if(!openC(pre)||vote(pre,j,true).pick==a)continue;
   for(int v=0;v<39;v++)if(v!=5&&via(pre,v,5)==16){
    p<<m<<','<<t<<','<<v<<','<<!!(pre.g[v]&32)<<','<<!!(pre.longer[v]&32)<<','<<!!(pre.derived[v]&32)<<','<<!!(pre.g[v]&~g.g[v]&32)<<','<<!!(g.f[v]&32)<<'\n';
   }
  }
 }
}
