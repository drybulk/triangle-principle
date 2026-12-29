#include "fold.hpp"
// The wrapper supplies the existing action and signal ports.
extern "C" int proposal(Packed*buf,int n,int count,int plus,int minus,int mode,int kind,
 const char*law,B x,int tie){
 string arm(law);Core q{n,mode,kind,arm};
 G g=unpack(*buf);q.tick(g,pulses(x));
 int best=-2,pick=0;
 for(int j=0;j<count;j++){
   int a=1+(tie+j)%count;G h=g;q.tick(h,pulses(bit(a)));
   B pos=0,neg=0;
   EACH(s,x){
     pos|=join66(h,s,a,plus,mask(48)^mask(n));
     neg|=join66(h,s,a,minus,mask(48)^mask(n));
   }
   int score=int(!!pos)-int(!!neg);
   if(score>best){best=score;pick=a;}
 }
 q.tick(g,pulses(bit(pick)));*buf=pack(g);return pick;
}
