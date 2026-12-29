#include "core.hpp"
#include "world.hpp"
int cmask(const G&g){int v=0;for(int j=0;j<4;j++)if(role(g,j))v|=1<<j;return v;}
int main(){
 cout<<"mode,law,bi,k,seed,arm,half,n,exact,best,bothC,bothExact,up,down,readC,cut,cutGood,old,downOld,released,keep00,keepBoth,firstDrop00,free00,firstExact,endC,peak,mixed,fire,pass\n";
 ofstream trace("trace.csv"),blind("blind.csv");
 trace<<"seed,arm,t,pair,goal,table,preC,postC,old,retired,free,cut,onlyC,onlyD\n";
 blind<<"mode,bi,seed,rolesLost,identical,visibleLost\n";
 for(int mode:{6,7})for(string law:{"absentConfirm","missConfirm","sufficient"})
 for(int bi:{0,1})for(int k=0;k<4;k++)for(int seed=0;seed<24;seed++){
  Tape tape(seed);Kernel q{6,mode,law,bool(k&1),bool(k&2)};
  Packed prefix;int firstOK=0;
  for(int arm:{0,1,2,3}){
   if(arm==3&&(law!="sufficient"||k!=3))continue;
   G g=unpack(prefix);Count c;int goal=arm==1?6:9,N=arm==2?96:32;
   B zero=role(g,0),old=zero|role(g,3),ret=0,free=0;
   int exact=0,best=0,run=0,both=0,good=0,cut=0,cutGood=0,hold=0,hboth=0,drop=0,reuse=0,first=0,peak=0,mixed=0;
   mt19937 rng(98100+seed);int triple[3];
   for(int t=0;t<N;t++){
    int j=tape.v[t%32+(arm!=0)*32];
    if(arm==2){
     if(t%3==0){iota(triple,triple+3,1);for(int z=2;z>0;z--)swap(triple[z],triple[rng()%(z+1)]);}
     j=triple[t%3];
    }
    int tab=0,pre=cmask(g),delta=0,onlyC=0,onlyD=0;
    for(int l=0;l<4;l++){
     Count d;G b=g;q.tick(b,pairIn(l,bi),true,d);
     bool y=q.predict(b)[0]&32;
     if(y)tab|=1<<l;
     if(k==3&&law=="sufficient"&&bi){
      G a=b,d2=b;
      for(int m=6;m<48;m++){
       G &z=(b.longer[m]&32)?d2:a;
       z.g[m]&=~B(32);z.derived[m]&=~B(32);z.longer[m]&=~B(32);z.f[m]&=~B(32);z.life[m][5]=0;
      }
      if(q.predict(a)[0]&32)onlyC|=1<<l;
      if(q.predict(d2)[0]&32)onlyD|=1<<l;
     }
     if(y&&l==j)EACH(m,cs(b)&b.f[0])if(quiet66(b,m,5)){
      G z=b;z.g[m]&=~B(32);z.derived[m]&=~B(32);z.longer[m]&=~B(32);z.life[m][5]=0;
      delta+=!(q.predict(z)[0]&32);
     }
    }
    cut+=delta;cutGood+=delta*(tab==goal);both+=pre==goal;good+=pre==goal&&tab==goal;
    exact+=tab==goal;run=tab==goal?run+1:0;best=max(best,run);if(!first&&run)first=t+1;
    auto step=[&](Rows i){
     B was=cs(g);q.tick(g,i,true,c);
     ret|=was&old&~cs(g);free|=ret&~used(g,48);
     if(!drop&&(ret&zero))drop=t+1;
     if(!reuse&&(free&zero))reuse=t+1;
     peak=max(peak,pc(used(g,48)&~B(63)));
     for(int m=6;m<48;m++)mixed+=pc(identity(g,m))>1;
    };
    step(pairIn(j,bi));assert(bool(q.predict(g)[0]&32)==bool(tab&bit(j)));
    step(input((goal&bit(j))?32:0,bi));step({});
    hold+=zero&&!(zero&ret)&&role(g,0)==zero;
    hboth+=pc(old)==2&&!ret&&cmask(g)==9;
    if(mode==7&&bi&&k==3&&law=="sufficient")
     trace<<seed<<','<<arm<<','<<t<<','<<j<<','<<goal<<','<<tab<<','<<pre<<','<<cmask(g)<<','<<old<<','<<ret<<','<<free<<','<<delta<<','<<onlyC<<','<<onlyD<<'\n';
   }
   if(!arm){
    prefix=pack(g);firstOK=best>=4&&good&&cutGood&&cmask(g)==9;
    if(law=="sufficient"&&k==3){
     G x=g,y=g,z=g;Count d;
     for(int stage=0;stage<3;stage++){
      Rows observed=stage==0?pairIn(0,bi):input(stage==1?32:0,bi);
      q.tick(z,observed,true,d);
      q.tick(x,stage==0?pairIn(0,bi):Rows{},true,d); // world did not produce y
      q.tick(y,stage==1?Rows{}:observed,true,d); // the y observation was lost
     }
     blind<<mode<<','<<bi<<','<<seed<<','<<pc(role(g,0)&~role(x,0))<<','<<(!memcmp(&x,&y,sizeof x))<<','<<pc(role(g,0)&~role(z,0))<<'\n';
    }
   }
   bool pass=arm==1&&firstOK&&best>=4&&good&&cutGood&&pc(free)==2&&cmask(g)==6;
   cout<<mode<<','<<law<<','<<bi<<','<<k<<','<<seed<<','<<arm<<','<<bool(arm)<<','<<N<<','<<exact<<','<<best<<','<<both<<','<<good<<','<<c.up<<','<<c.down<<','<<c.readC<<','<<cut<<','<<cutGood<<','<<pc(old)<<','<<pc(ret)<<','<<pc(free)<<','<<hold<<','<<hboth<<','<<drop<<','<<reuse<<','<<first<<','<<cmask(g)<<','<<peak<<','<<mixed<<','<<c.fire<<','<<pass<<'\n';
  }
 }
}
