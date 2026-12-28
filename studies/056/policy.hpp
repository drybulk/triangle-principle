#pragma once
#include "../052/policy.hpp"
inline Delta50 step56(Graph&g,int n,const R&i,const std::string&arm,bool multi=true,bool enableUp=true,bool enableDown=true,bool both=false){
    if(!multi||arm.find("Confirm")==std::string::npos)
        return step52(g,n,i,arm,enableUp,enableDown);
    auto flat=project52(g);
    Delta50 d;
    // Same XOR and observation gate as 050, allowing multiple paths.
    for(int a=0;a<n;a++)if(i[a]){
        EACH(b,flat.g[a]){
            B seen=i[a]&~bit(a), quiet=~flat.f[b]&~bit(a);
            if(both&&!(flat.f[a]&bit(b)))d.promote[b]|=seen&flat.f[b]&flat.derived[b];
            if(flat.f[a]&bit(b)){
                d.promote[b]|=seen&quiet&flat.derived[b];
                if(arm=="missConfirm")d.demote[b]|=quiet&flat.longer[b]&~seen;
            }else if(arm=="absentConfirm")d.demote[b]|=seen&flat.longer[b];
        }
    }
    for(int b=0;b<n;b++){
        d.promote[b]&=~i[b];d.demote[b]&=~i[b];
    }
    if(!enableUp)d.promote={};
    if(!enableDown)d.demote={};
    R c{};
    for(int j=0;j<n;j++){
        B old=g.derived[j]&g.longer[j];
        d.demote[j]&=old;
        c[j]=(old&~d.demote[j]&~i[j])|d.promote[j];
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

inline Delta50 stepBoth56(Graph&g,int n,const R&i,const std::string&arm,bool enableUp=true,bool enableDown=true){
    return step56(g,n,i,arm,true,enableUp,enableDown,true);
}
