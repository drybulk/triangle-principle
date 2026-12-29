// Return the ordinary post-state plus the actual XOR premise union before this write.
#include "../061/audit.hpp"
extern "C" void observe(void* buf,const char*arm,int mode,B mask,B*out) {
 Graph g; memcpy(&g,buf,sizeof g);
 R used{};g.infer({39,8,4,true,World},&used);
 R paths{};
 for(int a=0;a<39;a++)paths[a]=via(g,a,5);
 if(mask&32)for(int s=7;s<39;s++)if((g.f[0]&bit(s))&&(g.f[s]&32)){
    auto h=g;h.f[s]&=~B(32);
    B path=via(h,0,5);assert(path&bit(s));
    out[120+s]=pc(path);
    auto alt=step60(h,39,pulse(mask),arm,mode);
    out[160+s]=bool(alt.promote[s]&32);
    out[200+s]=bool(alt.promote[4]&32);
 }
 auto d=step60(g,39,pulse(mask),arm,mode);
 for(int a=0;a<39;a++){
    out[a]=used[a];out[40+a]=paths[a];out[80+a]=d.promote[a];
 }
 memcpy(buf,&g,sizeof g);
}
