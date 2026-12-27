#pragma once
#include "../047/policy.hpp"

// Read pre-state only. credit is transient; no paths or counts survive the tick.
inline R eligible49(const Graph& g,int n,const R&i,bool sole){
    R credit{},multiple{};
    if(sole)g.infer({n,8,4,true,World},nullptr,&multiple);
    for(int a=0;a<n;a++){
        B target=i[a]&~multiple[a]&~bit(a);
        if(!target)continue;
        EACH(b,g.g[a]){
            B c=target&((g.f[a]&bit(b))?(g.g[b]^g.f[b]):g.f[b]);
            if(c){credit[a]|=bit(b);credit[b]|=c;}
        }
    }
    for(int j=0;j<n;j++)credit[j]&=g.derived[j]&~i[j];
    return credit;
}
inline void apply49(Graph& g,int n,const R&i,const R&credit){
    for(int j=0;j<n;j++){
        g.longer[j]|=credit[j];
        g.derived[j]&=~credit[j];
        EACH(k,credit[j])g.life[j][k]=32;
    }
    step47(g,n,i,"pin");
}
inline R step49(Graph&g,int n,const R&i,const std::string&arm){
    if(arm!="hit"&&arm!="sole"){step47(g,n,i,arm);return {};}
    R credit=eligible49(g,n,i,arm=="sole");
    apply49(g,n,i,credit);
    return credit;
}
