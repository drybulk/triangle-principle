#pragma once
#include "../052/policy.hpp"
#include <cassert>
// Incident external events. Count a node once per graph beat, even in a chord.
inline B touches57(const R&i,int n){
    B seen=0;
    for(int u=0;u<n;u++)if(i[u])seen|=bit(u)|i[u];
    return seen;
}
inline Delta50 step57(Graph&g,int n,const R&i,const std::string&arm,int clock,bool enableUp=true,bool enableDown=true){
    assert(clock>=0&&clock<=3);
    B seen=touches57(i,n);
    // Cancel exactly one pending decrement on untouched short edges.
    // No read or credit decision in step52 consults remaining life.
    for(int u=0;u<n;u++){
        bool src=seen&bit(u);
        B due=clock==0?~B(0):clock==1?seen:clock==2?(src?~B(0):0):(src?~B(0):seen);
        EACH(v,g.g[u]&~(g.longer[u]|due))++g.life[u][v];
    }
    return step52(g,n,i,arm,enableUp,enableDown);
}
static_assert(sizeof(Graph)==2880);
