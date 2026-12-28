#pragma once
#include "../058/policy.hpp"
// Mode bit 0: only a sole externally fired 10 may earn C.
// Mode bit 1: a previously stored D cannot refire from W on this update.
// 4: keep normal unique credit as fallback. 5: also suppress D refire only
// at a source receiving a simultaneous external input.
// 6: contact suppression alone, no provenance tag.
// Top bit of existing lifetime byte, meaningful only on active observed edges.
// Mask off before *all* expiry arithmetic, including compensated local steps.
inline Delta50 step59(Graph&g,int n,const R&i,const std::string&arm,int c,int mode,long* count=nullptr,bool up=true,bool down=true){
    assert(c!=4 && c<=8 && mode>=0 && mode<7);
    if(!mode)return step58(g,n,i,arm,c,up,down);
    B seen=touches57(i,n);
    if(c>=5&&!seen)return {};
    R prev{};
    bool split=((mode&1)||mode==4)&&arm!="pin"&&up;
    if(split)for(int a=0;a<n;a++)EACH(b,g.f[a]&~g.derived[a]){
        if(g.life[a][b]&128){prev[a]|=bit(b);g.life[a][b]&=127;}
    }
    auto oldD=g.derived;
    for(int a=0;a<n;a++)oldD[a]&=~g.longer[a];
    Delta50 d;
    if(!split)d=step58(g,n,i,arm,c,up,down);
    else{
        auto flat=project52(g);
        d=changes(flat,n,i,arm=="missConfirm",arm=="absentConfirm");
        R before=d.promote;if(mode<4)d.promote={};
        for(int a=0;a<n;a++)if(i[a]){
            B once=0,multi=0;
            EACH(b,prev[a]){
                B z=i[a]&g.g[b]&~g.f[b]&~bit(a);
                multi|=once&z;once|=z;
            }
            EACH(b,prev[a])d.promote[b]|=once&~multi&~g.f[b]&oldD[b]&~i[b];
        }
        int clk=c<5?c:c-5;
        R retained{};
        for(int a=0;a<n;a++){
            if(count)*count+=__builtin_popcountll(before[a]^d.promote[a]);
            bool src=seen&bit(a);
            B due=!clk?~B(0):clk==1?seen:clk==2?(src?~B(0):0):(src?~B(0):seen);
            EACH(b,g.g[a]&~(g.longer[a]|due))++flat.life[a][b];
            d.demote[a]&=down?g.derived[a]&g.longer[a]:0;
            retained[a]=(g.derived[a]&g.longer[a]&~(d.demote[a]|i[a]))|d.promote[a];
        }
        apply49(flat,n,i,d.promote);
        for(int a=0;a<n;a++){
            flat.longer[a]&=~d.demote[a];
            flat.derived[a]|=retained[a]|d.demote[a];
            EACH(b,d.demote[a])flat.life[a][b]=4;
            EACH(b,i[a])flat.life[a][b]|=128;
        }
        g=flat;
    }
    if((mode&2)||mode==5)for(int a=0;a<n;a++){
        if(mode>=5){bool contact=false;for(int b=0;b<n;b++)contact|=bool(i[b]&bit(a));if(!contact)continue;}
        B drop=oldD[a]&~i[a]&~g.longer[a];
        if(count)*count+=__builtin_popcountll(g.f[a]&drop);
        g.f[a]&=~drop;
    }
    return d;
}
static_assert(sizeof(Graph)==2880);
