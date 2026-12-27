#pragma once
#include "../044/engine.hpp"
#include <string>
struct Audit {int promote=0,hold=0,drop=0;};
inline void step(Graph &g,int n,const R &i,const std::string &policy,Audit *stats=nullptr,int skip=-1){
    Law law{n,8,4,true,(policy=="all"||policy=="allPin")?Long:World};
    R p=g.infer(law);
    bool keep=policy=="allPin"||policy=="pin"||policy=="replace";
    R promoted=g.write(law,p,i,skip);
    if(!keep && policy!="ttl128" && !stats)return;
    for(int j=0;j<n;j++){
        if(stats)stats->promote+=__builtin_popcountll(promoted[j]);
        if(policy=="replace" && promoted[j]){
            B drop=g.longer[j]&~i[j];
            g.longer[j]&=~drop;
            EACH(k,drop)g.life[j][k]=8;
            if(stats)stats->drop+=__builtin_popcountll(drop);
        }
        if(keep){
            EACH(k,g.longer[j]){
                if(stats && !(i[j]&bit(k)))stats->hold++;
                g.life[j][k]=32;
            }
        }
        if(policy=="ttl128"){
            EACH(k,g.longer[j]&i[j])g.life[j][k]=128;
        }
    }
}
