#include "core.hpp"
Rows input(B x,bool bi){Rows i{};i[0]=x;return bi?pulses(x):i;}
Rows pairIn(int j,bool bi){return input(bit(1+j%2)|bit(3+j/2),bi);}
B cs(const G&g){B z=0;for(int m=6;m<48;m++)if(g.longer[m]&32)z|=bit(m);return z;}
int identity(const G&g,int m){
 int r=0;for(int j=0;j<4;j++)if(g.g[1+j%2]&g.g[3+j/2]&bit(m))r|=1<<j;return r;
}
int main(){
 ofstream trace("trace.csv");
 trace<<"k,mode,law,bi,flip,seed,t,pair,target,table,Cpairs,old,pending,free,readCut,fullC,withoutC,withoutD\n";
 cout<<"k,mode,law,bi,flip,seed,half,exact,reverse,best,up,down,readC,cut,firstC,old,retired,released,peak,mixed,blocked,fire,learn,fullC,pass\n";
 for(int k:{0,1,2,3})for(int mode:{6,7})for(string law:{"missConfirm","absentConfirm"})
 for(int bi:{0,1})for(int flip:{1,0})for(int seed=0;seed<24;seed++){
  Kernel q{6,mode,law,bool(k&1),bool(k&2)};
  Packed state;mt19937 rng(45100+seed);int arr[4];bool both=true;
  B old=0,retired=0,freed=0;int decisive=0;
  for(int half:{0,1}){
   Count c;int target=flip&&half?6:9,exact=0,rev=0,best=0,run=0,peak=0,mix=0,blocked=0,cut=0,full=0,start=0;
   for(int t=half*32;t<half*32+32;t++){
    if(t%4==0){iota(arr,arr+4,0);for(int j=3;j>0;j--)swap(arr[j],arr[rng()%(j+1)]);}
    G g=unpack(state);int j=arr[t%4],table=0,ctab=0,delta=0,woC=0,woD=0;
    if(t==32)EACH(m,cs(g))if(identity(g,m)&9)old|=bit(m);
    for(int l=0;l<4;l++){
     G b=g;Count d;q.tick(b,pairIn(l,bi),true,d);
     bool out=q.predict(b)[0]&32;if(out)table|=1<<l;
     if(k==3&&!bi){
      G x=b,y=b;
      for(int m=6;m<48;m++){
       G &z=(b.longer[m]&32)?x:y;
       z.g[m]&=~B(32);z.f[m]&=~B(32);z.longer[m]&=~B(32);z.derived[m]&=~B(32);z.life[m][5]=0;
      }
      if(q.predict(x)[0]&32)woC|=1<<l;
      if(q.predict(y)[0]&32)woD|=1<<l;
     }
     EACH(m,cs(b)&b.f[0])if(!(b.f[m]&32)){
      ctab|=1<<l;G z=b;z.g[m]&=~B(32);z.derived[m]&=~B(32);z.longer[m]&=~B(32);z.life[m][5]=0;
      if(j==l&&out&&!(q.predict(z)[0]&32))delta++;
     }
    }
    cut+=delta;decisive+=delta;
    full+=ctab==target;exact+=table==target;rev+=table==(target^15);
    run=table==target?run+1:0;best=max(best,run);
    auto step=[&](Rows i){
     B was=cs(g);q.tick(g,i,true,c);
     B now=cs(g);retired|=old&was&~now;freed|=retired&~used(g,48);
     if(k&1)EACH(m,now){
      for(int u=0;u<6;u++)assert(!((g.g[u]&~g.longer[u])&bit(m)));
      assert(pc(identity(g,m))==1&&(g.longer[0]&bit(m)));
     }
     peak=max(peak,pc(used(g,48)&~B(63)));
     for(int m=6;m<48;m++)mix+=pc(identity(g,m))>1;
    };
    int fire=c.fire;step(pairIn(j,bi));blocked+=fire==c.fire;
    assert(bool(q.predict(g)[0]&32)==bool(table&bit(j)));
    step(input((target&bit(j))?32:0,bi));step({});
    int mask=0;EACH(m,cs(g))mask|=identity(g,m);
    if(!start&&mask)start=t%32+1;
    if(k==3&&mode==7&&!bi&&law=="absentConfirm")trace<<k<<','<<mode<<','<<law<<','<<bi<<','<<flip<<','<<seed<<','<<t<<','<<j<<','<<target<<','<<table<<','<<mask<<','<<old<<','<<(retired&~freed)<<','<<freed<<','<<delta<<','<<ctab<<','<<woC<<','<<woD<<'\n';
    state=pack(g);
   }
   both&=best>=4;
   bool pass=half&&flip&&both&&decisive&&old&&freed;
   cout<<k<<','<<mode<<','<<law<<','<<bi<<','<<flip<<','<<seed<<','<<half<<','<<exact<<','<<rev<<','<<best<<','<<c.up<<','<<c.down<<','<<c.readC<<','<<cut<<','<<start<<','<<pc(old)<<','<<pc(retired)<<','<<pc(freed)<<','<<peak<<','<<mix<<','<<blocked<<','<<c.fire<<','<<c.learn<<','<<full<<','<<pass<<'\n';
  }
 }
}
