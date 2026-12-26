#pragma once
#include <array>
#include <cstdint>
using B=uint64_t;
using R=std::array<B,40>;
inline B bit(int i){return B(1)<<i;}
#define EACH(j,v) for(B j##r=(v),j=0;j##r&&((j=__builtin_ctzll(j##r)),true);j##r&=j##r-1)
enum Mode{Fixed,Short,World,Repeat,Long};
struct Law{int n,k,s;bool xorMode;Mode mode;};
struct Graph{
    R g{},f{},derived{},longer{};
    unsigned char life[40][40]{};
    R infer(Law l,R* used=nullptr,R* multi=nullptr)const{
        R p{};
        for(int a=0;a<l.n;a++)EACH(b,l.xorMode?g[a]:f[a]){
            B v=(l.xorMode?((f[a]&bit(b))?g[b]^f[b]:f[b]):g[b])&~bit(a);
            if(!v)continue;
            if(used){(*used)[a]|=bit(b);(*used)[b]|=v;}
            if(multi)(*multi)[a]|=p[a]&v;
            p[a]|=v;
        }
        return p;
    }
    R write(Law l,const R&p,const R&i,int skip=-1){
        R promote{};
        for(int a=0;a<l.n;a++){
            B old=g[a];f[a]=i[a]|p[a];
            if(l.mode==World)promote[a]=i[a]&derived[a];
            if(l.mode==Repeat)promote[a]=i[a]&old&~(derived[a]|longer[a]);
            if(skip>=0&&skip/40==a)promote[a]&=~bit(skip%40);
            B fresh=p[a]&~(old|i[a]);
            longer[a]|=promote[a]|(l.mode==Long?i[a]:0);
            derived[a]=(derived[a]|fresh)&~i[a];
            B keep=0;
            EACH(b,old|f[a]){
                B q=bit(b);auto& t=life[a][b];
                if((i[a]&q)||(l.mode==Fixed&&(p[a]&q)))t=longer[a]&q?32:l.k;
                else if(fresh&q)t=l.s;
                else --t;
                if(t)keep|=q;
            }
            g[a]=keep;f[a]&=keep;derived[a]&=keep;longer[a]&=keep;
        }
        return promote;
    }
};
