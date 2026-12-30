#include "core.hpp"
#include "world.hpp"
int main(){
 cout<<"gate,legacy,scene,mode,seed,arm,n,exact,best,both,hold,cut,old,down,free,wCases,wHit,wDirect,wEssential,wFlip,correctFlip,wFP,peak,full,born,pass,evict,denied,errors,refute,refuted,released\n";
 string law="sufficient";
 for(int gate:{1,4,5})for(int legacy:{0,1})for(int refute:{0,1})for(int scene:{0,1,5})for(int mode:{6,7})for(int seed=0;seed<24;seed++){
  int n=scene?11:6;outer=n;Kernel q{n,mode,law,gate,legacy,refute};Tape tape(seed);Packed prefix;bool first=false;
  for(int arm:{0,1,2}){
   int goal=arm==1?6:9,N=arm==2?96:32;G g=unpack(prefix);Count c;
   B old=role(g,0)|role(g,3),ret=0,released=0;
   int exact=0,best=0,both=0,hold=0,cut=0,peak=0,full=0,run=0,wCases=0,wHit=0,wDirect=0,wEssential=0,wFlip=0,correctFlip=0,wFP=0;
   mt19937 r(98100+seed),noise(6100+seed+arm*100);int tr[3];
   for(int t=0;t<N;t++){
    int j=tape.v[t%32+(arm!=0)*32];
    if(arm==2){if(t%3==0){iota(tr,tr+3,1);for(int z=2;z>0;z--)swap(tr[z],tr[r()%(z+1)]);}j=tr[t%3];}
    bool u=noise()%2;
    B U=bit(6),W=bit(7),bg=bit(8)|bit(9)|bit(10);
    auto frame=[&](int l,int ph){
     B x=ph==0?bit(1+l%2)|bit(3+l/2):ph==1&&bool(goal&bit(l))?32:0;
     if(scene)x|=bg|(ph!=0||u?U:0)|(ph!=1||u?W:0);
     if(scene==5&&(ph==2||(ph==1&&u)))x^=bit(10);

     Rows i=pulses(x);

     if(scene)assert(pc(x)>=4);
     return i;
    };
    int table=0,loss=0;for(int l=0;l<4;l++){
     G b=g;Count tmp;q.tick(b,frame(l,0),true,tmp);
     auto p=q.predict(b)[0];if(p&32)table|=1<<l;
     if(l!=j)continue;
     EACH(m,cs(b)&b.f[0])if(quiet66(b,m,5)){
      G z=b;z.g[m]&=~B(32);z.longer[m]&=~B(32);z.derived[m]&=~B(32);z.life[m][5]=0;
      loss+=bool(p&32)&&!(q.predict(z)[0]&32);
     }
     if(scene){
      auto saved=u;u=!u;G alt=g;q.tick(alt,frame(l,0),true,tmp);u=saved;bool flip=bool(p&W)!=bool(q.predict(alt)[0]&W);wFlip+=flip;correctFlip+=flip&&bool(p&W)==u;
      if(u){
       wCases++;wHit+=!!(p&W);wDirect+=quiet66(b,6,7);
       G z=b;z.g[6]&=~W;z.f[6]&=~W;z.derived[6]&=~W;z.longer[6]&=~W;z.life[6][7]=0;
       wEssential+=bool(p&W)&&!(q.predict(z)[0]&W);
      }else wFP+=!!(p&W);
     }
    }
    exact+=table==goal;run=table==goal?run+1:0;best=max(best,run);cut+=loss*(table==goal);
    both+=cmask(g)==goal&&table==goal;
    for(int ph=0;ph<3;ph++){
     B was=cs(g);q.tick(g,frame(j,ph),true,c);ret|=old&was&~cs(g);released|=ret&~used(g,48);
     int cnt=pc(used(g,48)&~mask(n));peak=max(peak,cnt);full+=cnt==48-n;
    }
    hold+=pc(old)==2&&!ret&&cmask(g)==9;
   }
   if(!arm){prefix=pack(g);first=best>=4&&cut&&both&&cmask(g)==9;}
   bool pass=arm==1&&first&&best>=4&&cut&&both&&pc(released)==2&&cmask(g)==6;
   cout<<gate<<','<<legacy<<','<<scene<<','<<mode<<','<<seed<<','<<arm<<','<<N<<','<<exact<<','<<best<<','<<both<<','<<hold<<','<<cut<<','<<pc(old)<<','<<pc(ret)<<','<<pc(released)<<','<<wCases<<','<<wHit<<','<<wDirect<<','<<wEssential<<','<<wFlip<<','<<correctFlip<<','<<wFP<<','<<peak<<','<<full<<','<<c.recruit<<','<<pass<<','<<c.evict<<','<<c.denied<<','<<c.errors<<','<<refute<<','<<c.refuted<<','<<c.released<<'\n';
  }
 }
}
