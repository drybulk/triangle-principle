#include "core.hpp"
extern "C" int proposal(Packed*buf,int n,int count,int plus,int minus,int mode,int kind,
 const char*law,B x,int tie){
 string arm(law);Kernel q{n,mode,arm,bool(kind&1),bool(kind&2)};
 Count c;G g=unpack(*buf);q.tick(g,pulses(x),true,c);
 int best=-2,pick=0;
 for(int j=0;j<count;j++){
   int a=1+(tie+j)%count;G h=g;q.tick(h,pulses(bit(a)),true,c);
   B output=q.predict(h)[0];
   int score=int(!!(output&bit(plus)))-int(!!(output&bit(minus)));
   if(score>best){best=score;pick=a;}
 }
 q.tick(g,pulses(bit(pick)),true,c);*buf=pack(g);return pick;
}
