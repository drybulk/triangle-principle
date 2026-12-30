#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
using namespace std;
#include "tape.hpp"
int main(){
 puts("rule,world,seed,arm,wasRejected,firstDirect,finalDirect,oldGone,wOK,wCut,yOK,bothLast4");
 for(int r:{0,3,4,7})for(int world:{0,1,2,3,4})for(int seed=0;seed<24;seed++){
  Tape tape(seed);Variant g;
  for(int arm=0;arm<3;arm++){
   mt19937 extra(57700+seed+100*arm);int target=arm==1?6:11,other=17-target,goal=arm==1?6:9;
   int init=g.e[target][7]==Graph::rejected,first=0,correct=0,cut=0,parity=0,run=0;
   mt19937 rng(91100+100*arm+seed);
   auto step=[&](Variant& b,int j,int u,int ph){
    bool q[48]{};
    if(!ph){q[u]=true;if(world>=2&&j>=0)q[1+j%2]=q[3+j/2]=true;}
    if(ph==1){q[7]=u==target;q[5]=j>=0&&world>=2&&(goal&(1<<j));}
    if(world){q[8]=q[9]=q[10]=true;if(world==3&&ph)q[8]=false;}
    b.tick(0,12,21,q,r);
   };
   int U[32];for(int t=0;t<32;t+=2){U[t]=rng()%2?6:11;U[t+1]=17-U[t];}
   for(int t=0;t<32;t++){
    int j=tape.v[32*(arm%2)+t];bool ok=true,yok=true,need=true;
    for(int l=0;l<(world>=2?4:1);l++)for(int u:{6,11}){
     Variant a=g;step(a,l,u,0);bool w=a.predict(0,12,21,7);
     ok&=w==(u==target);
     if(u==target)need&=w&&!a.predict(0,12,21,7,target);
     if(world>=2)yok&=a.predict(0,12,21,5)==bool(goal&(1<<l));
    }
    correct+=ok;cut+=ok&&need;parity+=world>=2&&yok;run=ok&&yok?run+1:0;
    if(world==4&&extra()%4==0)j=-1;for(int ph=0;ph<3;ph++)step(g,j,U[t],ph);
    if(!first&&g.e[target][7]==Graph::link)first=t+1;
   }
   printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",r,world,seed,arm,init,first,g.e[target][7]==Graph::link,g.e[other][7]!=Graph::link,correct,cut,parity,run>=4);
  }
 }
}
