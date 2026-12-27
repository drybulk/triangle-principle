#pragma once
#include "../050/policy.hpp"
// ext is the I component of this tick's F; no source survives the next write.
struct State {Graph g{}; R ext{};};
inline Delta50 boundary(const State&s,int n,const R&i,const std::string&a){
    const Graph&g=s.g;
    const bool miss=a.find("miss")==0,absent=a.find("absent")==0;
    const bool up=a.back()=='I'||a.find("Up")!=std::string::npos;
    const bool down=a.back()=='I'||a.find("Down")!=std::string::npos;
    R multi{};g.infer({n,8,4,true,World},nullptr,&multi);
    Delta50 d;
    for(int u=0;u<n;u++)if(i[u])EACH(b,g.g[u]){
        B obs=i[u]&~bit(u),quiet=~g.f[b]&~bit(u);
        bool f=g.f[u]&bit(b),e=s.ext[u]&bit(b);
        if(up?e:f)d.promote[b]|=obs&~multi[u]&quiet&g.derived[b];
        if(miss&&(down?e:f))d.demote[b]|=quiet&g.longer[b]&~obs;
        if(absent&&!(down?e:f))d.demote[b]|=obs&g.longer[b];
    }
    for(int j=0;j<n;j++){d.promote[j]&=~i[j];d.demote[j]&=~i[j];}
    return d;
}
inline void commit51(State&s,int n,const R&i,const Delta50&d){
    auto &g=s.g;
    apply49(g,n,i,d.promote);
    for(int j=0;j<n;j++){
        g.longer[j]&=~d.demote[j];g.derived[j]|=d.demote[j];
        EACH(k,d.demote[j])g.life[j][k]=4;
    }
    s.ext=i;
}
inline Delta50 step51(State&s,int n,const R&i,const std::string&a,const R*protect=nullptr){
    Graph&g=s.g;Delta50 d;
    if(a=="pin"||a=="ttl128"||a=="world"||a=="active"||a=="hit"||a=="sole"){
        d.promote=step50(g,n,i,a);s.ext=i;return d;
    }
    if(a.find("hit")==0||a.find("sole")==0){
        R multi{};
        if(a.find("sole")==0)g.infer({n,8,4,true,World},nullptr,&multi);
        for(int u=0;u<n;u++)if(i[u])EACH(b,g.g[u]){
            bool f=g.f[u]&bit(b);
            if(!(s.ext[u]&bit(b))&&(f||a.find("Strict")!=std::string::npos))continue;
            B v=i[u]&~bit(u)&~multi[u]&(f?(g.g[b]^g.f[b]):g.f[b]);
            if(v){d.promote[u]|=bit(b);d.promote[b]|=v;}
        }
        for(int j=0;j<n;j++)d.promote[j]&=g.derived[j]&~i[j];
    }else d=boundary(s,n,i,a);
    if(protect)for(int j=0;j<n;j++)d.demote[j]&=~(*protect)[j];
    commit51(s,n,i,d);return d;
}
