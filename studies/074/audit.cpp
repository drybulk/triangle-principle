#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
using namespace std;
#include "tape.hpp"
constexpr int n=11,L=20;
int inlet(const Graph& g,int m){
 int a=0;for(int x=1;x<n;x++)if(g.e[x][m])a|=1<<x;return a;
}
int pairmask(int j){return (1<<(1+j%2))|(1<<(3+j/2));}
int main(){
 puts("rule,world,seed,arm,birthY,erasedY,shrinks,pairByShrink,crossLoss,bgOnly,bare,cut,finalPairs,finalY,restoredLost,all64,last4,tailChanges,tailMistakes");
 for(int r:{0,1,2,3,7,8})for(int world:{0,1,2,3,4})for(int seed=0;seed<24;seed++){
  Tape tape(seed);Variant g;
  for(int arm:{0,1}){
   mt19937 noise(6100+seed+arm*100),extra(87000+seed+arm*100);
   int births=0,lost=0,shrinks=0,pairs=0,cross=0,bgonly=0,bare=0,cut=0,roles=0,total=0,putback=0,all=0,run=0;
   int goal=arm?6:9;
   auto step=[&](Variant& a,int j,int ph,bool u,int bg){
    bool q[48]{};if(!ph)q[1+j%2]=q[3+j/2]=true;
    q[5]=ph==1&&(goal&(1<<j));q[6]=ph||u;q[7]=ph!=1||u;
    for(int k=0;k<3;k++)q[k+8]=ph||(bg&(1<<k));
    if(world==4&&ph)q[8]=q[9]=q[10]=false;
    if(world==2&&ph==1)q[1+j%2]=true; // hold the real s for one more tick
    if(world==3&&ph)q[8]=false; // background 8 releases exactly like s and a
    a.tick(0,n,L,q,r);
   };
   for(int t=0;t<32;t++){
    bool ok=true;
    for(int j=0;j<4;j++)for(int u:{0,1})for(int bg=0;bg<8;bg++){
     Variant b=g;step(b,j,0,u,bg);
     ok&=b.predict(0,n,L,5)==bool(goal&(1<<j))&&b.predict(0,n,L,7)==u;
    }
    all+=ok;run=ok?run+1:0;
    int j=tape.v[32*arm+t],u=noise()%2,bg=(world==1||world==4)&&extra()%2?0:7;
    for(int ph=0;ph<3;ph++){
     Variant a=g;step(g,j,ph,u,bg);
     for(int m=n;m<L;m++){
      bool was=a.e[m][5],is=g.e[m][5];births+=!was&&is;lost+=was&&!is;
      if(!is)continue;
      int x=inlet(a,m),y=inlet(g,m);
      bgonly+=!(y&30);
      if(was&&x!=y&&(x&y)==y){
       shrinks++;pairs+=y==pairmask(j);
       for(int k=0;k<4;k++)if((x&pairmask(k))==pairmask(k)&&(y&pairmask(k))!=pairmask(k))cross++;
      }
     }
    }
   }
   for(int m=n;m<L;m++)if(g.e[m][5]){
    total++;for(int j=0;j<4;j++)if(inlet(g,m)==pairmask(j)&&g.e[m][5]==Graph::firm)roles|=1<<j;
   }
   for(int j=0;j<4;j++){
    Variant b=g;step(b,j,0,false,0);
    // Hold all learned edges fixed, expose only the two cue nodes.
    b.e[0][7]=b.e[7][0]=Graph::none;
    bool pred=b.predict(0,n,L,5);bare+=pred==bool(goal&(1<<j));
    if(pred&&(goal&(1<<j)))for(int m=n;m<L;m++)if(inlet(b,m)==pairmask(j)&&!b.predict(0,n,L,5,m)){
     cut++;b.e[8][m]=Graph::link;putback+=!b.predict(0,n,L,5);b.e[8][m]=Graph::none;}
   }
   Variant tail=g;int changes=0,mistakes=0;
   for(int t=0;t<1024;t++){
    int j=tape.v[32*arm+t%32],u=noise()%2,bg=(world==1||world==4)&&extra()%2?0:7;
    for(int ph=0;ph<3;ph++){
     Variant before=tail;step(tail,j,ph,u,bg);
     if(!ph)mistakes+=tail.predict(0,n,L,5)!=bool(goal&(1<<j));
     for(int m=n;m<L;m++)changes+=bool(before.e[m][5])!=bool(tail.e[m][5]);
    }
   }
   printf("%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d\n",r,world,seed,arm,births,lost,shrinks,pairs,cross,bgonly,bare,cut,roles==goal,total,putback,all,run>=4,changes,mistakes);
  }
 }
}
