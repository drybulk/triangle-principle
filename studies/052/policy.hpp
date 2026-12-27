#pragma once
#include "../050/policy.hpp"
// (derived,longer): O=00, D=10, C=11, L=01. Occupancy remains in g.
inline Graph project52(Graph g){
    for(int j=0;j<40;j++) g.derived[j]&=~g.longer[j];
    return g;
}
inline Delta50 step52(Graph&g,int n,const R&i,const std::string&arm,bool enableUp=true,bool enableDown=true){
    if(arm=="pin"||arm=="ttl128"||arm=="cue"||arm=="miss"||arm=="absent"){
        Delta50 d;
        if(arm=="cue"||arm=="miss"||arm=="absent")d=changes(g,n,i,arm=="miss",arm=="absent");
        step50(g,n,i,arm);return d;
    }
    bool repeat=arm.back()=='C',confirm=arm.find("Entry")==std::string::npos;
    auto flat=project52(g);
    auto d=changes(flat,n,i,arm.find("miss")==0,arm.find("absent")==0);
    if(!enableUp)d.promote={};
    if(!enableDown)d.demote={};
    R c{};
    for(int j=0;j<n;j++){
        B old=g.derived[j]&g.longer[j];
        d.demote[j]&=old;
        c[j]=(old&~d.demote[j]&~(confirm?i[j]:0))|d.promote[j];
        if(repeat)flat.longer[j]|=i[j]&g.g[j]&~(g.derived[j]|g.longer[j]);
    }
    apply49(flat,n,i,d.promote);
    for(int j=0;j<n;j++){
        flat.longer[j]&=~d.demote[j];
        flat.derived[j]|=c[j]|d.demote[j];
        EACH(k,d.demote[j])flat.life[j][k]=4;
    }
    g=flat;
    return d;
}
