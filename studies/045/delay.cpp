#include <bits/stdc++.h>
#include "../044/engine.hpp"
using namespace std;
constexpr int a=0,b=1,x=2,y=3,q=5;
constexpr B mask=(1<<x)|(1<<y);
int pop(B n){return __builtin_popcountll(n);}
int sizeG(const R &r){int n=0;for(B v:r)n+=pop(v);return n;}
struct Arm{string name; Mode mode;};
struct Result{
    B pred; int reg,dec,peak,edges,wide,stored,last,tag,read,prior;
};
using Tape=array<R,130>;
Tape noise(int seed,string kind){
    Tape z{};
    if(kind=="quiet")return z;
    mt19937 gen(seed);
    int off=kind=="apart"?6:0;
    for(int t=1;t<=128;t++){
        if(kind=="burst"&&t>12)break;
        B u,v;
        do{u=gen()%5;v=gen()%5;}while(u==v||(u==a&&(bit(v)&mask)));
        z[t][u+off]|=bit(v+off);
    }
    return z;
}
Result run(Arm arm,string start,const Tape& z,int d,int c){
    Law l{11,8,arm.mode==Fixed?8:4,true,arm.mode};
    Graph g;R expired{};Result r{};
    for(int t=-3;t<d;t++){
        R i{};
        if(t==-3&&start=="paths")i[b]=mask;
        if(t==-2&&start=="paths")i[a]=bit(b);
        if(t==-1&&start=="repeat")i[a]=mask;
        if(t==0)i[a]=bit(c);
        if(t>0&&t<=d-3)i=z[t];
        if(t==d-2)i[q]=bit(a);
        R p=g.infer(l);
        if(t==-1&&arm.name=="cutBirth")p[a]&=~bit(c);
        if(t==d-1){
            r.read=!!(g.g[a]&~g.f[a]&bit(c)); // q has only q->a active
            assert(g.g[q]==bit(a)&&g.f[q]==bit(a));
            assert(bool(p[q]&bit(c))==bool(r.read));
            r.prior=!!(g.longer[a]&bit(c));
            if(arm.name=="cutRead")p[q]&=~bit(c);
        }
        R old=g.derived;
        for(int j=0;j<l.n;j++){
            B reg=expired[j]&p[j]&~i[j];
            r.reg+=pop(reg);
            if(arm.name=="cutReg")p[j]&=~reg;
        }
        g.write(l,p,i,t==0&&arm.name=="cutProm"?40*a+c:-1);
        for(int j=0;j<l.n;j++){
            expired[j]=old[j]&~g.g[j];r.dec+=pop(expired[j]);
            assert(!(g.f[j]&~g.g[j]));
        }
        r.peak=max(r.peak,sizeG(g.g));
    }
    r.pred=g.g[q]&mask;r.wide=pop(g.g[q]);r.edges=sizeG(g.g);
    r.stored=!!(g.g[a]&bit(c));r.last=!!(g.longer[a]&bit(c));
    r.tag=!!(g.derived[a]&bit(c));
    return r;
}
#ifndef LIBRARY
int main(){
    ofstream pairs("pairs.csv");
    pairs<<"noise,delta,seed,other,hit,falseHit,h,f\n";
    cout<<"start,noise,delta,arm,n,hit,falseHit,only,wrong,both,empty,pair,distinct,reg,expired,maxG,G,qN,wideOne,stored,L,D,read,priorL,fpRemoved,fpAdded,tpRemoved,tpAdded\n";
    vector<Arm> arms={{"fixed",Fixed},{"short",Short},{"repeat",Repeat},{"world",World},{"all",Long},{"cutBirth",World},{"cutProm",World},{"cutRead",World},{"cutReg",World}};
    for(string start:{"paths","bare","repeat"})for(string kind:{"quiet","apart","shared","burst"}){
        if(start!="paths"&&kind!="quiet")continue;
        for(int d=4;d<=128;d++){
            if(d>36&&d!=64&&d!=128)continue;
            if(kind!="quiet"&&!set<int>{4,8,9,10,16,32,33,34,64,128}.count(d))continue;
            int S=kind=="quiet"?1:512;
            vector<Tape> bank;
            for(int j=0;j<S;j++)bank.push_back(noise(j,kind));
            for(auto arm:arms){
                int hit=0,fp=0,only=0,wrong=0,both=0,empty=0,pairOK=0,diff=0,rg=0,ex=0,mx=0,gs=0,w=0,st=0,ll=0,dd=0,rd=0,pl=0,fr=0,fa=0,tr=0,ta=0;
                double one=0;
                for(const auto& z:bank){
                    B prev=0;
                    for(int c:{x,y}){
                        auto r=run(arm,start,z,d,c);
                        B target=bit(c),other=mask^target;
                        bool h=r.pred&target,f=r.pred&other;
                        hit+=h;fp+=f;only+=h&&!f;wrong+=f&&!h;both+=f&&h;empty+=!f&&!h;
                        if(c==y){pairOK+=prev==bit(x)&&r.pred==bit(y);diff+=prev!=r.pred;}
                        prev=r.pred;
                        rg+=r.reg;ex+=r.dec;mx=max(mx,r.peak);gs+=r.edges;w+=r.wide;
                        one+=double(h)/r.wide;st+=r.stored;ll+=r.last;dd+=r.tag;rd+=r.read;pl+=r.prior;
                        if(start=="paths"&&arm.name!="world"){
                            B u=run({"world",World},start,z,d,c).pred;
                            pairs<<kind<<','<<d<<','<<(&z-bank.data())<<','<<arm.name<<','<<bool(u&target)<<','<<bool(u&other)<<','<<h<<','<<f<<'\n';
                        }
                        if(arm.name=="world"){
                            auto p=run({"cutReg",World},start,z,d,c).pred;
                            fr+=f&&!(p&other);fa+=!f&&bool(p&other);
                            tr+=h&&!(p&target);ta+=!h&&bool(p&target);
                        }
                    }
                }
                cout<<start<<','<<kind<<','<<d<<','<<arm.name;
                for(int v:{2*S,hit,fp,only,wrong,both,empty,pairOK,diff,rg,ex,mx,gs,w})cout<<','<<v;
                cout<<','<<setprecision(12)<<one;
                for(int v:{st,ll,dd,rd,pl,fr,fa,tr,ta})cout<<','<<v;
                cout<<'\n';
            }
        }
    }
}
#endif
