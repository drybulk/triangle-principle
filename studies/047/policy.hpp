#pragma once
#include "../046/policy.hpp"
// Only previously active L edges from a source with an observed successor can fall.
inline int step47(Graph &g,int n,const R &i,const std::string &policy){
    if(policy!="active"){
        step(g,n,i,policy);
        return 0;
    }
    R drop{};
    for(int u=0;u<n;u++)if(i[u])drop[u]=g.longer[u]&g.f[u]&~i[u];
    step(g,n,i,"pin");
    int lost=0;
    for(int u=0;u<n;u++)if(drop[u]){
        g.longer[u]&=~drop[u];
        EACH(v,drop[u]){g.life[u][v]=8;++lost;}
    }
    return lost;
}
