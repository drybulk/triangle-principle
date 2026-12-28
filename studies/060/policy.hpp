#pragma once
#include "../059/policy.hpp"
inline Delta50 step60(Graph&g,int n,const R&i,const std::string&arm,int mode){
 if(mode!=7)return step59(g,n,i,arm,0,mode);
 auto before=g.g;
 auto d=step59(g,n,i,arm,0,6);
 B dst=0;for(int a=0;a<n;a++)dst|=i[a];
 EACH(b,dst)g.f[b]&=~(g.derived[b]&~g.longer[b]&~before[b]);
 return d;
}
