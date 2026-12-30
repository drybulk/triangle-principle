#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
using namespace std;
#include "tape.hpp"
struct Input{bool x[48]{};};
int main(){
cout<<"scene,slots,rule,seed,arm,exact,best,end,firm,hold,cut,drop,full,peak,wGood,wNeed,wHit,wFP,bgFail,uFail,pass,strong,bothU,noBG,allW,stable8,allOld,freed,keptSlots,exactPair,minWidth,maxWidth,dead,refresh,coinc,isolated,matched,startRoles,role00,keep00\n";
for(int scene:{0,1,5})for(int slots:{9})for(int rule:{3,4,13,14,23,24,33,34})for(int seed=0;seed<24;seed++){
 int n=scene?11:6,L=n+slots;Variant prefix;Tape tape(seed);bool prior=false,strong=false,paired=false;
 for(int arm:{0,1,2}){
 Variant g=prefix;int goal=arm==1?6:9,N=arm==2?96:32;
 int exact=0,best=0,run=0,end=0,firm=0,hold=0,cut=0,drop=0,full=0,peak=0,wGood=0,wNeed=0,wHit=0,wFP=0,bgFail=0,uFail=0;
 mt19937 noise(6100+seed+arm*100),r(98100+seed);int tr[3];
 auto step=[&](Variant& a,Input i){a.tick(0,n,L,i.x,rule);};
 auto mask=[&](Variant& a){int z=0;for(int m=n;m<L;m++)if(a.e[m][5]==Variant::firm)
   for(int l=0;l<4;l++)if(a.e[1+l%2][m]&&a.e[3+l/2][m])z|=1<<l;return z;};
 int bothU=0,noBG=0,allW=0,stable8=0,run8=0,retired=0,nOld=0,intact=0,refresh=0;
 int coinc=0,isolated=0;bool alive[48]{},pending[48]{};
 for(int m=n;m<L;m++)if(g.e[m][5]==Variant::firm){alive[m]=true;nOld++;}
 int start=mask(g),role00=0,keep00=0;bool intact00=start&1;bool kept=mask(g)==9;
 for(int t=0;t<N;t++){
  int j=tape.v[t%32+(arm!=0)*32];
  if(arm==2){if(t%3==0){iota(tr,tr+3,1);for(int z=2;z>0;z--)swap(tr[z],tr[r()%(z+1)]);}j=tr[t%3];}
  bool u=noise()%2;
  auto frame=[&](int l,int ph,bool U){
   Input a;if(!ph)a.x[1+l%2]=a.x[3+l/2]=true;
   if(ph==1)a.x[5]=goal&(1<<l);
   if(scene){a.x[6]=ph!=0||U;a.x[7]=ph!=1||U;a.x[8]=a.x[9]=true;a.x[10]=scene==1||(!ph||(ph==1&&!U));}
   return a;
  };
  int alt=0,minus=0;bool wok=true;int tab=0,delta=0,bf=0,uf=0;
  for(int l=0;l<4;l++){
   Variant a=g;step(a,frame(l,0,u));bool y=a.predict(0,n,L,5);if(y)tab|=1<<l;
   if(scene){
    Variant b=g;step(b,frame(l,0,!u));alt|=int(b.predict(0,n,L,5))<<l;
    wok&=a.predict(0,n,L,7)==u&&b.predict(0,n,L,7)!=u;
    Input f=frame(l,0,u);f.x[8]=false;Variant z=g;step(z,f);minus|=int(z.predict(0,n,L,5))<<l;
   }else alt=minus=tab;
   if(j!=l)continue;
   if(y)for(int m=n;m<L;m++)if(a.e[m][5]==Variant::firm&&a.e[1+l%2][m]&&a.e[3+l/2][m]&&!a.predict(0,n,L,5,m))delta++;
   if(scene){
    Variant b=g;step(b,frame(l,0,!u));bool w=a.predict(0,n,L,7),v=b.predict(0,n,L,7);
    wHit+=w&&u;wFP+=w&&!u;wGood+=w==u&&w!=v;wNeed+=w==u&&w!=v&&!((u?a:b).predict(0,n,L,7,6));
    uf+=y!=b.predict(0,n,L,5);
    Input q=frame(l,0,u);q.x[8]=false;Variant d=g;step(d,q);bf+=y!=d.predict(0,n,L,5);
   }
  }
  bool all=tab==goal&&alt==goal;bothU+=all;noBG+=minus==goal;allW+=scene&&wok;
  stable8=max(stable8,run8=all&&wok?run8+1:0);
  coinc+=tab==goal&&mask(g)==goal;end=tab;exact+=tab==goal;best=max(best,run=(tab==goal?run+1:0));cut+=delta*(tab==goal);
  bgFail+=bf*(tab==goal);uFail+=uf*(tab==goal);
  for(int ph=0;ph<3;ph++){
   int pre=mask(g);step(g,frame(j,ph,u));int post=mask(g);drop+=__builtin_popcount((pre&9)&~post);
   int k=0;for(int m=n;m<L;m++)k+=g.e[0][m]!=0;peak=max(k,peak);full+=k==slots;
   for(int m=n;m<L;m++)if(alive[m]&&g.e[m][5]!=Variant::firm){
    alive[m]=false;pending[m]=true;retired++;refresh+=bool(g.e[0][m]);}
   for(int m=n;m<L;m++)if(pending[m]&&!g.e[0][m]){isolated++;pending[m]=false;}
   kept&=post==9;intact00&=bool(post&1);
  }
  role00+=mask(g)&1;keep00+=intact00;intact+=kept&&retired==0;firm+=mask(g)==goal;hold+=kept;
 }
 int pair=0,lo=49,hi=0,dead=0;for(int x=0;x<n;x++)for(int z=0;z<n;z++)dead+=g.e[x][z]==Variant::rejected;
 for(int m=n;m<L;m++)if(g.e[m][5]==Variant::firm){
  int k=0;for(int x=1;x<n;x++)k+=bool(g.e[x][m]);lo=min(lo,k);hi=max(hi,k);pair+=k==2;}
 bool ok=best>=4&&cut&&mask(g)==goal,strict=ok&&stable8>=4&&run8>=4;
 if(!arm){prefix=g;prior=ok;strong=strict;paired=ok&&coinc;}
 cout<<scene<<','<<slots<<','<<rule<<','<<seed<<','<<arm<<','<<exact<<','<<best<<','<<end<<','<<firm<<','<<hold<<','<<cut<<','<<drop<<','<<full<<','<<peak<<','<<wGood<<','<<wNeed<<','<<wHit<<','<<wFP<<','<<bgFail<<','<<uFail<<','<<(prior&&arm==1&&ok&&drop>=2)<<','<<(arm==1&&strong&&strict&&retired==nOld)<<','<<bothU<<','<<noBG<<','<<allW<<','<<stable8<<','<<nOld<<','<<retired<<','<<intact<<','<<pair<<','<<(hi?lo:0)<<','<<hi<<','<<dead<<','<<refresh<<','<<coinc<<','<<isolated<<','<<(arm==1&&paired&&ok&&coinc&&isolated==nOld)<<','<<start<<','<<role00<<','<<keep00<<'\n';
 }
}
}
