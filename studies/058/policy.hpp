#pragma once
#include "../057/policy.hpp"
// 0..3: wall and local expiry. 4: hold expiry on empty input only.
// 5..8: skip empty beats, retain 0..3 respectively for nonempty beats.
// 9: also freeze writes outside the incident set, keeping the original read gate.
inline Delta50 step58(Graph&g,int n,const R&i,const std::string&arm,int clock,bool enableUp=true,bool enableDown=true){
    assert(clock>=0&&clock<=9);
    B seen=touches57(i,n);
    if(clock>=5&&!seen)return {};
    if(clock!=9){
        int base=clock<4?clock:clock==4?int(!seen):clock-5;
        return step57(g,n,i,arm,base,enableUp,enableDown);
    }
    Graph old=g;
    auto d=step57(g,n,i,arm,3,enableUp,enableDown);
    // Parallel writes: restore nonincident edges including miss demotions.
    for(int a=0;a<n;a++)if(!(seen&bit(a))){
        d.promote[a]&=seen; d.demote[a]&=seen;
        EACH(b,(old.g[a]|g.g[a])&~seen)g.life[a][b]=old.life[a][b];
        for(auto row:{&Graph::g,&Graph::f,&Graph::derived,&Graph::longer})
            (g.*row)[a]=((g.*row)[a]&seen)|((old.*row)[a]&~seen);
    }
    return d;
}
