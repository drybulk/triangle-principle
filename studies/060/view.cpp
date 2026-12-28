#include "policy.hpp"
#include <cstring>
extern "C" void view(void* data,const char*arm,int mode,B mask,B*out){
 Graph g;memcpy(&g,data,sizeof g);
 out[16]=0;for(int a=1;a<=4;a++)out[16]|=g.derived[a]&g.longer[a]&~g.f[a]&96;
 R i{};i[0]=mask;EACH(b,mask)i[b]=1;
 step60(g,39,i,arm,mode);
 int j=0;
 for(int a=1;a<=4;a++)for(int c=5;c<=6;c++){
   B m=bit(c);
   out[j++]=!!(g.g[a]&m)+2*!!(g.f[a]&m)+4*!!(g.derived[a]&m)+8*!!(g.longer[a]&m);
 }
 // All ordinary 10/01 paths with a currently pulsed sensory source and action pivot.
 for(int a=1;a<=4;a++)for(int c=5;c<=6;c++){
   B via=0;
   EACH(s,mask&~B(127))if((g.g[s]&bit(a))&&(g.g[a]&bit(c))&&
     bool(g.f[s]&bit(a))!=bool(g.f[a]&bit(c)))via|=bit(s);
   out[j++]=via;
 }
}
