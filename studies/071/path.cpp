#include "core.hpp"
#include "world.hpp"
int main(){
 cout<<"gate,mode,phase,total,good,bad,flat,withoutPriority,withoutEdge,requiresEdge,viaC,viaD,viaInternal,exclusiveC,withoutInternal,requiresInternal,withoutInternalC,requiresInternalC,withoutVetoB,withoutVetoA\n";
 string law="sufficient";B U=bit(6),W=bit(7),bg=7ULL<<8;
 for(int gate:{0,1,3,4,5,7})for(int mode:{6,7})for(int phase:{0,1}){
  int nor=0,need=0,noc=0,needc=0,nb=0,na=0,good=0,bad=0,raw=0,noedge=0,req=0,C=0,D=0,M=0,only=0;
  Kernel q{11,mode,law,gate,1},plain{11,mode,law,gate,2};
  for(int seed=0;seed<24;seed++){
   Tape tape(seed);G g;Count c;
   for(int arm=0;arm<=phase;arm++){
    mt19937 rng(6100+seed+arm*100);
    for(int t=0;t<32;t++){
     int j=tape.v[32*arm+t];bool u=rng()%2;
     B cue=bg|W|bit(1+j%2)|bit(3+j/2);
     G a=g,b=g;q.tick(a,pulses(cue|U),true,c);q.tick(b,pulses(cue),true,c);
     g=u?a:b;
     if(arm==phase){
      auto yes=[&](const G&x){return bool(q.predict(x)[0]&W);};
      bool hit=yes(a)&&!yes(b);
      good+=hit;bad+=!yes(a)&&yes(b);raw+=bool(plain.predict(a)[0]&W)&&!(plain.predict(b)[0]&W);
      B via=0;
      EACH(v,a.g[0]){
       bool act=a.f[0]&bit(v);
       if((act?(a.g[v]^a.f[v]):v<11?a.f[v]:0)&W)via|=bit(v);
      }
      if(hit){
       bool isC=via&U&&a.longer[6]&a.derived[6]&W;
       C+=isC;D+=bool(via&U)&&!(a.longer[6]&W);M+=bool(via&~mask(11));only+=isC&&via==U;
      }
      if(hit){nb+=bool(plain.predict(b)[0]&W);na+=bool(plain.predict(a)[0]&W);}
      for(int onlyC:{0,1}){
       G x=a,z=b;
       for(G* T:{&x,&z})for(int m=11;m<48;m++)if(!onlyC||(T->longer[m]&W)){
        T->g[m]&=~W;T->f[m]&=~W;T->derived[m]&=~W;T->longer[m]&=~W;T->life[m][7]=0;
       }
       bool ok=yes(x)&&!yes(z);
       if(onlyC){noc+=ok;needc+=hit&&!ok;}else{nor+=ok;need+=hit&&!ok;}
      }
      for(auto x:{&a,&b}){x->g[6]&=~W;x->f[6]&=~W;x->longer[6]&=~W;x->derived[6]&=~W;x->life[6][7]=0;}
      bool after=yes(a)&&!yes(b);noedge+=after;req+=hit&&!after;
     }
     q.tick(g,pulses(bg|U|(u?W:0)|((arm?6:9)&bit(j)?32:0)),true,c);q.tick(g,pulses(bg|U|W),true,c);
     auto copy=unpack(pack(g));assert(!memcmp(&copy,&g,sizeof g));
    }
   }
  }
  cout<<gate<<','<<mode<<','<<phase<<",768,"<<good<<','<<bad<<','<<768-good-bad<<','<<raw<<','<<noedge<<','<<req<<','<<C<<','<<D<<','<<M<<','<<only<<','<<nor<<','<<need<<','<<noc<<','<<needc<<','<<nb<<','<<na<<'\n';
 }
}
