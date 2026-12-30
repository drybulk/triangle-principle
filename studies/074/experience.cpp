#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
using namespace std;
#include "tape.hpp"
int main(){
 puts("rule,slots,vary,seed,arm,all64,last4,cut,shortest,full");
 for(int rule=0;rule<9;rule++)for(int slots:{9})for(int vary:{0,1})for(int seed=0;seed<24;seed++){
  Variant g;int L=11+slots;Tape tape(seed);
  for(int arm:{0,1}){
   mt19937 noise(6100+seed+arm*100),extra(87000+seed+arm*100);
   int n=0,run=0,cut=0,full=0,lo=49;
   auto step=[&](Variant& a,int j,int ph,bool u,int bg){
    bool q[48]{};if(!ph)q[1+j%2]=q[3+j/2]=true;
    q[5]=ph==1&&((arm?6:9)&(1<<j));q[6]=ph||u;q[7]=ph!=1||u;
    for(int k=0;k<3;k++)q[k+8]=ph||(bg&(1<<k));
    a.tick(0,11,L,q,rule);
   };
   for(int t=0;t<32;t++){
    bool ok=true;int decisive=0;
    for(int j=0;j<4;j++)for(int u:{0,1})for(int bg=0;bg<8;bg++){
     Variant b=g;step(b,j,0,u,bg);bool y=b.predict(0,11,L,5);
     ok&=y==bool((arm?6:9)&(1<<j))&&b.predict(0,11,L,7)==u;
     if(!bg&&y)for(int m=11;m<L;m++)if(b.e[m][5]==Variant::firm&&!b.predict(0,11,L,5,m))decisive++;
    }
    n+=ok;run=ok?run+1:0;cut+=ok*decisive;
    int u=noise()%2,bg=vary&&extra()%2?0:7;
    for(int ph=0;ph<3;ph++){step(g,tape.v[32*arm+t],ph,u,bg);
     int k=0;for(int m=11;m<L;m++)k+=bool(g.e[0][m]);full+=k==slots;}
   }
   for(int m=11;m<L;m++)if(g.e[m][5]==Variant::firm){
    int k=0;for(int x=1;x<11;x++)k+=bool(g.e[x][m]);lo=min(lo,k);}
   printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",rule,slots,vary,seed,arm,n,run>=4,cut,lo==49?0:lo,full);
  }
 }
}
