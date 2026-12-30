#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
using namespace std;
#include "tape.hpp"
constexpr int n=11;
int inlet(const Graph& g,int m){
 int a=0;for(int x=1;x<n;x++)if(g.e[x][m])a|=1<<x;return a;
}
int pairmask(int j){return (1<<(1+j%2))|(1<<(3+j/2));}
int main(){
 puts("rule,slots,world,seed,arm,all64,last4,yAll,finalPairs,bare,cut,tailChanges,tailMistakes,full,fullBirth,crossBirth,negativeBirth,blocked,duplicate,contained,firmChecks,damage,yTrue,yFalse,truePromoted,falsePromoted,trueCleared,falseCleared,falseFirstMiss,firmParent,protectedParent,deniedFull,deniedCross,deniedNegative,retired,retiredFirm,retiredY,foldRetire,badRetireY,reused,validLost,singleLost");
 for(int slots:{9})for(int r:{3,4,13,14,23,24,33,34})for(int world=0;world<=6;world++)for(int seed=0;seed<24;seed++){

  int L=n+slots;Tape tape(seed);Variant g;
  for(int arm:{0,1}){
   mt19937 noise(6100+seed+arm*100),extra(87000+seed+arm*100);
   int bare=0,cut=0,roles=0,all=0,run=0,yAll=0,full=0,checks=0,damage=0,dup=0,denied[3]{},born[3]{},contained=0;
   int src[48]{},prom[3]{},del[3]{},added[3]{},bad=0,parents=0,safe=0;
   int retired=0,rf=0,ry=0,fr=0,br=0,reused=0,vl=0,sl=0;int goal=arm?6:9;
   auto step=[&](Variant& a,int j,int ph,bool u,int bg,bool train=false){
    bool q[48]{};if(!ph)q[1+j%2]=q[3+j/2]=true;
    q[5]=ph==1&&(goal&(1<<j));q[6]=ph||u;q[7]=ph!=1||u;
    for(int k=0;k<3;k++)q[k+8]=ph||(bg&(1<<k));
    if(world>=4&&ph)q[8]=q[9]=q[10]=false;
    if(world==6)q[6]=q[7]=false;
    if(world==2&&ph==1)q[1+j%2]=true;
    if(world==3&&ph)q[8]=false;
    if(!train){a.tick(0,n,L,q,r);return;}
    Variant before=a;int kind[48]{},parent[48]{};bool gone[48]{};
    a.tick(0,n,L,q,r,[&](int z,int p,int m,bool mark,int event){
     if(event==2){
      assert(!gone[m]&&before.e[p][z]==(r>=20?Graph::firm:Graph::trial)&&q[z]&&before.fires(0,n,p));
      int x=inlet(before,p),y=inlet(before,m);assert(x!=y&&(x&y)==x);
      retired++;rf+=before.e[m][z]==Graph::firm;ry+=z==5;fr+=__builtin_popcount(x)==1;
      if(z==5){bool ok=false;for(int l=0;l<4;l++)if((goal&(1<<l))&&(x&pairmask(l))==pairmask(l))ok=true;br+=!ok;
       bool valid=false;for(int l=0;l<4;l++)if((goal&(1<<l))&&(y&pairmask(l))==pairmask(l))valid=true;
       vl+=!ok&&valid;sl+=!ok&&valid&&__builtin_popcount(x)==1;}
      gone[m]=true;src[m]=0;return;
     }
     if(event==1&&gone[m])reused++;
     int k=mark?2:p<0?0:1;
     if(!event){dup++;return;}if(event<0){denied[k]++;return;}
     born[k]++;if(z==5&&k){kind[m]=k;parent[m]=p;}
    });
    int count=0;
    for(int m=n;m<L;m++){
     count+=bool(a.e[0][m]);
     for(int z=1;z<n;z++)if(!gone[m]&&before.e[m][z]==Graph::firm&&(!before.fires(0,n,m)||q[z])){
      if(r>=20&&q[z]&&before.fires(0,n,m)&&__builtin_popcount(inlet(before,m))==1&&a.e[m][z]==Graph::none)continue;
      checks++;damage+=a.e[m][z]!=Graph::firm||inlet(before,m)!=inlet(a,m);}
     if(src[m]&&before.fires(0,n,m)){
      if(!q[5]){del[src[m]]++;if(src[m]==2)bad+=a.e[m][5]==Graph::none;src[m]=0;}
      else if(before.e[m][5]==Graph::trial){
       prom[src[m]]+=a.e[m][5]==Graph::firm;
       if(!a.e[m][5])src[m]=0;}
     }
     if(!a.e[m][5])src[m]=0;
     if(kind[m]){
      int x=inlet(a,m);bool good=false;
      for(int l=0;l<4;l++)if((goal&(1<<l))&&(x&pairmask(l))==pairmask(l))good=true;
      src[m]=good?1:2;added[src[m]]++;
      int p=parent[m];if(before.e[p][5]==Graph::firm){parents++;safe+=a.e[p][5]==Graph::firm&&inlet(before,p)==inlet(a,p);}
     }
     if(a.e[m][5])for(int b=n;b<L;b++)if(b!=m&&a.e[b][5]){
      int x=inlet(a,m),v=inlet(a,b);assert(x!=v);contained+=(x&v)==v;}
    }
    full+=count==slots;
   };
   auto background=[&](){return world>=5?(1<<(extra()%3)):(world==1||world==4)&&extra()%2?0:7;};
   for(int t=0;t<32;t++){
    bool ok=true,yy=true;
    for(int j=0;j<4;j++)for(int u=0;u<(world==6?1:2);u++)for(int bg=0;bg<8;bg++){
     Variant b=g;step(b,j,0,u,bg);yy&=b.predict(0,n,L,5)==bool(goal&(1<<j));
     ok&=world==6||b.predict(0,n,L,7)==u;
    }
    yAll+=yy;ok&=yy;all+=ok;run=ok?run+1:0;
    int j=tape.v[32*arm+t],u=noise()%2,bg=background();
    for(int ph=0;ph<3;ph++)step(g,j,ph,u,bg,true);
   }
   for(int m=n;m<L;m++)for(int j=0;j<4;j++)if(inlet(g,m)==pairmask(j)&&g.e[m][5]==Graph::firm)roles|=1<<j;
   for(int j=0;j<4;j++){
    Variant b=g;step(b,j,0,false,0);b.e[0][7]=b.e[7][0]=Graph::none;
    bool pred=b.predict(0,n,L,5);bare+=pred==bool(goal&(1<<j));
    if(pred&&(goal&(1<<j)))for(int m=n;m<L;m++)if(inlet(b,m)==pairmask(j)&&!b.predict(0,n,L,5,m))cut++;
   }
   Variant tail=g;int changes=0,mistakes=0;
   for(int t=0;t<(slots==9?1024:0);t++){
    int j=tape.v[32*arm+t%32],u=noise()%2,bg=background();
    for(int ph=0;ph<3;ph++){
     Variant before=tail;step(tail,j,ph,u,bg);
     if(!ph)mistakes+=tail.predict(0,n,L,5)!=bool(goal&(1<<j));
     for(int m=n;m<L;m++)changes+=bool(before.e[m][5])!=bool(tail.e[m][5]);
    }
   }
   cout<<r;
   for(int k:{slots,world,seed,arm,all,int(run>=4),yAll,int(roles==goal),bare,cut,slots==9?changes:-1,slots==9?mistakes:-1,full,born[0],born[1],born[2],denied[0]+denied[1]+denied[2],dup,contained,checks,damage,added[1],added[2],prom[1],prom[2],del[1],del[2],bad,parents,safe,denied[0],denied[1],denied[2],retired,rf,ry,fr,br,reused,vl,sl})cout<<','<<k;
   cout<<'\n';
  }
 }
}
