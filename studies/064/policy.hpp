#pragma once
#include "../060/policy.hpp"
// k=0 baseline, 1 all empty beats, 2 first empty beat. The optional
// bit lives in an unused diagonal cell. One means previous beat empty. At reset F is empty, so no comparison can fire.
inline Delta50 step64(Graph&g,int n,const R&i,const std::string&arm,int code,bool enabled=true){
 int k=code/10,m=code%10;
 if(!k)return step60(g,n,i,arm,m);
 assert((k==1||k==2)&&(m==6||m==7)&&arm=="missConfirm");
 bool seen=touches57(i,n);
 bool compare=!seen&&(k==1||!g.life[0][0]);
 assert(!(g.g[0]&1));
 g.life[0][0]=0;
 R loss{};
 if(enabled&&compare){
    for(int a=0;a<n;a++)EACH(b,g.f[a])
        loss[b]|=g.derived[b]&g.longer[b]&~g.f[b]&~bit(a);
 }
 auto d=step60(g,n,i,arm,m);
 for(int b=0;b<n;b++){
    d.demote[b]|=loss[b];
    g.longer[b]&=~loss[b];
    EACH(c,loss[b])g.life[b][c]=4;
 }
 assert(!g.life[0][0]);
 if(k==2)g.life[0][0]=!seen;
 return d;
}
static_assert(sizeof(Graph)==2880);
