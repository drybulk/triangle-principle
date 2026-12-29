#include "core.hpp"
#include "world.hpp"
int main(){
 cout<<"scene,mode,seed,phase,cases,changes,added,removed,directNew,directLost,required,observedLeg,flipGood,flipBad,flipFlat\n";
 string law="sufficient";
 for(int scene:{1,3})for(int mode:{6,7})for(int seed=0;seed<24;seed++){
  Kernel q{11,mode,law,7,5},base{11,mode,law,7,0};G g;Count c;Tape tape(seed);
  for(int arm:{0,1}){
   mt19937 rng(6100+seed+arm*100);int change=0,plus=0,minus=0,newD=0,lost=0,req=0,alone=0,good=0,bad=0,flat=0;
   for(int t=0;t<32;t++){
    int j=tape.v[t+32*arm];bool u=rng()%2;
    B U=bit(6),W=bit(7),bg=7ULL<<8,cur=bg|bit(1+j%2)|bit(3+j/2)|W;
    G tmp=g;q.tick(tmp,pulses(cur|(u?0:U)),true,c);
    q.tick(g,pulses(cur|(u?U:0)),true,c);
    B z=q.predict(g)[0],old=base.predict(g)[0];
    change+=z!=old;plus+=pc(z&~old);minus+=pc(old&~z);
    newD+=u&&(z&W)&&!(old&W);lost+=u&&!(z&W)&&(old&W);
    bool hit=z&W,alt=q.predict(tmp)[0]&W;
    flat+=hit==alt;good+=hit!=alt&&hit==u;bad+=hit!=alt&&hit!=u;
    if(u&&hit){
      G a=g;a.g[6]&=~W;a.f[6]&=~W;a.life[6][7]=0;a.longer[6]&=~W;a.derived[6]&=~W;
      req+=!(q.predict(a)[0]&W);
      if((g.g[6]&~g.derived[6]&W)&&(g.life[0][6]&16))alone++;
    }
    Rows i=pulses(bg|U|(u?W:0)|((arm?6:9)&bit(j)?32:0));
    if(scene==3&&u)i[6]|=W;
    q.tick(g,i,true,c);q.tick(g,pulses(bg|U|W),true,c);
    auto back=unpack(pack(g));assert(!memcmp(&back,&g,sizeof g));
   }
   cout<<scene<<','<<mode<<','<<seed<<','<<arm<<",32,"<<change<<','<<plus<<','<<minus<<','<<newD<<','<<lost<<','<<req<<','<<alone<<','<<good<<','<<bad<<','<<flat<<'\n';
  }
 }
}
