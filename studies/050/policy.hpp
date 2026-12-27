#pragma once
#include "../049/policy.hpp"
struct Delta50 { R promote{},demote{}; };
inline Delta50 changes(const Graph &g,int n,const R&i,bool miss,bool absent){
    R multi{};g.infer({n,8,4,true,World},nullptr,&multi);
    Delta50 d;
    for(int a=0;a<n;a++)if(i[a]){
        EACH(b,g.g[a]){
            B observed=i[a]&~bit(a);
            B quiet=~g.f[b]&~bit(a);
            if(g.f[a]&bit(b)){
                d.promote[b]|=observed&~multi[a]&quiet&g.derived[b];
                if(miss)d.demote[b]|=quiet&g.longer[b]&~observed;
            } else if(absent)d.demote[b]|=observed&g.longer[b];
        }
    }
    for(int b=0;b<n;b++){
        d.promote[b]&=~i[b]; d.demote[b]&=~i[b];
    }
    return d;
}
inline R step50(Graph&g,int n,const R&i,const std::string&arm){
    if(arm!="cue"&&arm!="miss"&&arm!="absent")return step49(g,n,i,arm);
    auto d=changes(g,n,i,arm=="miss",arm=="absent");
    apply49(g,n,i,d.promote);
    for(int j=0;j<n;j++){
        g.longer[j]&=~d.demote[j];g.derived[j]|=d.demote[j];
        EACH(k,d.demote[j])g.life[j][k]=4;
    }
    return d.promote;
}
