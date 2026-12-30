#ifdef PRIOR
#include "../071/core.hpp"
#else
#include "core.hpp"
#endif
#include "world.hpp"
int main(){
 cout<<"scene,gate,legacy,refute,mode,seed,arm,trial,pair,free,status,competitors,bgD,priorMissD,rescue,priorRescue,postC\n";
 string law="sufficient";outer=11;const B pool=mask(48)^mask(11),bg=7ULL<<8,Y=32;
#ifdef PRIOR
 for(int scene:{1})for(int gate:{5})for(int legacy:{-1})for(int ref:{0})
#else
 for(int scene:{1,5})for(int gate:{1,4,5})for(int legacy:{0,1})for(int ref:{0,1})
#endif
 for(int mode:{6,7})for(int seed=0;seed<24;seed++){
#ifdef PRIOR
  Kernel q{11,mode,law,5,1};
#else
  Kernel q{11,mode,law,gate,legacy,ref};
#endif
  G g;Tape tape(seed);Count c;bool ever[4]{},exitSeen[4]{},won[4]{};B missed=0;
  auto route=[&](int j){return pool&g.g[1+j%2]&g.g[3+j/2];};
  auto outputs=[&](){B b=0;EACH(m,pool)if(g.g[m]&Y)b|=bit(m);return b;};
  auto step=[&](Rows i){
   B wrong=0;EACH(m,pool&g.f[0])if(!(i[0]&Y)&&quiet66(g,m,5)&&!(g.longer[m]&Y))wrong|=bit(m);
   B prev[48]{};for(int u=1;u<11;u++)EACH(m,g.g[u]&pool)prev[m]|=bit(u);
   q.tick(g,i,true,c);missed=(missed|wrong)&outputs()&~cs(g);
   EACH(m,missed){B now=0;for(int u=1;u<11;u++)if(g.g[u]&bit(m))now|=bit(u);
    if(prev[m]!=now||(g.f[m]&Y))missed&=~bit(m);}
   for(int j=0;j<4;j++){ever[j]|=bool(route(j));exitSeen[j]|=bool(route(j)&outputs());won[j]|=bool(route(j)&cs(g));}
  };
  for(int arm:{0,1}){
   mt19937 noise(6100+seed+arm*100);
   for(int t=0;t<32;t++){
    int j=tape.v[t+32*arm],a=1+j%2,s=3+j/2;bool u=noise()%2,positive=(arm?6:9)&bit(j);
    B pair=bit(a)|bit(s);
    step(pulses(bg|pair|128|(u?64:0)));
    Rows result=pulses((bg&~(scene==5&&u?bit(10):0))|64|(u?128:0)|(positive?Y:0));
    if(positive){
     B r=route(j),out=outputs(),ready=0,distract=0;
     EACH(m,g.f[0]&pool)if(quiet66(g,m,5)){
      ready|=bit(m);
      if(!(cs(g)&bit(m))&&((g.g[a]|g.g[s])&bit(m))&&((g.g[8]|g.g[9]|g.g[10])&bit(m)))distract|=bit(m);
     }
     B rivals=ready&~r;
     string status=!r?(!ever[j]?"never":won[j]?"lostAfterC":"lostBeforeC"):
       !(r&out)?(exitSeen[j]?"lostExit":"noExit"):(r&cs(g))?"C":!(r&ready)?"inactive":rivals?"collision":"sole";
     auto rescue=[&](B x){if(status!="collision"||!x)return false;G z=g;Count d;z.f[0]&=~x;q.tick(z,result,true,d);return bool(cs(z)&r);};
     cout<<scene<<','<<gate<<','<<legacy<<','<<ref<<','<<mode<<','<<seed<<','<<arm<<','<<t<<','<<j<<','<<pc(pool&~used(g,48))<<','<<status<<','<<pc(rivals)<<','<<pc(distract)<<','<<pc(missed&rivals)<<','<<rescue(distract)<<','<<rescue(missed&rivals)<<',';
     step(result);cout<<bool(cs(g)&route(j))<<'\n';
    }else step(result);
    step(pulses((scene==5?bg^bit(10):bg)|192));
   }
  }
 }
}
