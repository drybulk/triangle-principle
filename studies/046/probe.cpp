#include <bits/stdc++.h>
#include "policy.hpp"
using namespace std;
constexpr int a=0,b=1,x=2,y=3,q=5;
constexpr B answers=(1<<x)|(1<<y);
using Tape=array<R,257>;
using Pair=array<Graph,2>;
vector<string> policies={"world","all","ttl128","pin","replace","allPin","noFirst"};
int num(B v){return __builtin_popcountll(v);}
Tape tape(int seed,bool free){
    Tape z{};mt19937 rng(seed);
    for(int t=1;t<=256;t++){
        int u,v;
        do{u=rng()%5;v=rng()%5;}while(u==v||(!free&&!u&&(bit(v)&answers)));
        z[t][u]=bit(v);
    }
    return z;
}
void contact(Graph& g,int c,string policy,Audit &log,int lag=1,bool hide=false,bool cut=false){
    R i{};i[b]=answers;step(g,6,i,policy,&log);
    i={};i[a]=bit(b);step(g,6,i,policy,&log);
    for(int t=0;t<lag;t++)step(g,6,{},policy,&log);
    i={};if(!hide)i[a]=bit(c);
    step(g,6,i,policy,&log,cut?c:-1);
}
struct Score{
    int h=0,f=0,ok=0,rev=0,empty=0,distinct=0,live=0,L=0;
    double wide=0;
    void add(const Pair &s,bool open){
        int mask[2];
        for(int j:{0,1}){
            const auto& g=s[j];B target=bit(x+j);
            assert(g.g[q]==1&&g.f[q]==1);
            auto p=g.infer({6,8,4,!open,World})[q];
            assert(p==(open?g.g[a]:g.g[a]&~g.f[a]));
            mask[j]=(p&answers)>>x;
            h+=!!(p&target);f+=!!(p&(answers^target));
            empty+=!mask[j];live+=!!(g.g[a]&target);L+=!!(g.longer[a]&target);
            wide+=double(!!(p&target))/(1+num(p));
        }
        ok+=mask[0]==1&&mask[1]==2;
        rev+=mask[0]==2&&mask[1]==1;
        distinct+=mask[0]!=mask[1];
    }
};
void advance(Pair &s,const R &i,string policy,Audit &log){
    for(auto& g:s)step(g,6,i,policy,&log);
}
string key(const Pair &s){
    string k;
    for(auto&g:s)for(int u=0;u<5;u++){
        for(B v:{g.f[u],g.g[u],g.derived[u],g.longer[u]})k+=char(v);
        for(int j=0;j<5;j++)k+=char(g.life[u][j]);
    }
    return k;
}
void tail(Pair s,string policy,string arm,string kind,int seed,ostream &out){
    map<string,int> seen;
    vector<array<Score,2>> tests;Audit dummy;
    R cue{};cue[q]=1;
    vector<string> W;
    for(int t=12;;t++){
        auto [it,newkey]=seen.emplace(key(s),t);
        if(!newkey){
            int j=it->second;
            int wp=1;
            for(;wp<t-j;wp++){
                if((t-j)%wp)continue;
                bool good=true;
                for(int k=j;k<t;k++)if(W[k-12]!=W[j+(k-j)%wp-12])good=false;
                if(good)break;
            }
            for(int o:{0,1}){
                int ok=0,rev=0,diff=0,margin=0,l=0;
                for(int u=j;u<t;u++){
                    auto &r=tests[u-12][o];
                    ok+=r.ok;rev+=r.rev;diff+=r.distinct; margin+=r.h-r.f;l+=r.L;
                }
                out<<arm<<','<<kind<<','<<wp<<','<<seed<<','<<o<<','<<j<<','<<t-j<<','<<ok<<','<<rev<<','<<diff<<','<<margin<<','<<l<<'\n';
            }
            return;
        }
        if(t>1000000)throw runtime_error("cycle unresolved");
        string ws;
        for(int h:{0,1})for(int u=0;u<5;u++)EACH(v,s[h].g[u])
            EACH(c,s[h].g[v]&~bit(u))
                if(bool(s[h].f[u]&bit(v))!=bool(s[h].f[v]&bit(c)))
                    ws+=char(h*125+25*u+5*v+c);
        W.push_back(ws);
        Pair fork=s;advance(fork,cue,policy,dummy);
        tests.emplace_back();
        for(int o:{0,1})tests.back()[o].add(fork,o);
        advance(s,{},policy,dummy);
    }
}
void collision(){
    ofstream out("collision.csv");
    out<<"policy,pulse,firstEqual,L,hit,fp,pair\n";
    for(string policy:{"pin","replace","ttl128","world","allPin"})for(int pulse=1;pulse<=12;pulse++){
        Pair s{};Audit l;int first=-1;
        for(int j:{0,1})contact(s[j],x+j,policy,l);
        for(int t=1;t<=254;t++){
            R i{};if(t==pulse)i[a]=answers;
            advance(s,i,policy,l);
            auto k=key(s);
            if(k.substr(0,k.size()/2)==k.substr(k.size()/2)){
                if(first<0)first=t;
            }else assert(first<0);
        }
        R cue{};cue[q]=1;advance(s,cue,policy,l);
        Score r;r.add(s,false);
        out<<policy<<','<<pulse<<','<<first<<','<<r.L<<','<<r.h<<','<<r.f<<','<<r.ok<<'\n';
    }
}
int main(){
    collision();
    ofstream out("delay.csv"),cycles("cycles.csv"),ctrl("control.csv");
    cycles<<"policy,kind,Wperiod,seed,open,start,period,correct,reverse,distinct,margin,L\n";
    ctrl<<"policy,test,promote,hold,drop,L,hit,fp,pair\n";
    out<<"policy,kind,d,open,n,hit,fp,empty,pair,reversePair,distinct,stored,L,wideOne,promote,hold,drop\n";
    R cue{};cue[q]=1;
    for(auto arm:policies){
        string policy=arm=="noFirst"?"pin":arm;
        if(arm!="noFirst")
        for(string test:{"once","hide","gap","late","skip","same","switch","back"}){
            Pair s{}; Audit log;
            for(int j:{0,1}){
                auto &g=s[j];int c=x+j;
                contact(g,c,policy,log,test=="gap"?2:test=="late"?5:1,test=="hide",test=="skip");
                if(test=="same"||test=="switch"||test=="back"){
                    for(int t=0;t<16;t++)step(g,6,{},policy,&log);
                    contact(g,test=="same"?c:x+1-j,policy,log);
                    if(test=="back"){
                        for(int t=0;t<16;t++)step(g,6,{},policy,&log);
                        contact(g,c,policy,log);
                    }
                }
                for(int t=0;t<256;t++)step(g,6,{},policy,&log);
            }
            if(test=="switch")swap(s[0],s[1]); // score latest action
            advance(s,cue,policy,log);Score v;v.add(s,false);
            ctrl<<policy<<','<<test<<','<<log.promote<<','<<log.hold<<','<<log.drop<<','<<v.L<<','<<v.h<<','<<v.f<<','<<v.ok<<'\n';
        }
        for(string kind:{"quiet","shared","burst","free","freeBurst"}){
            int N=kind=="quiet"?1:512;
            map<int,array<Score,2>> totals;map<int,Audit> logs;
            for(int seed=0;seed<N;seed++){
                Pair s{}; Audit log;auto z=tape(seed,kind=="free"||kind=="freeBurst");
                for(int j:{0,1})contact(s[j],x+j,policy,log,1,false,arm=="noFirst");
                for(int t=0;t<=253;t++){
                    if(t)advance(s,(kind=="shared"||kind=="free"||((kind=="burst"||kind=="freeBurst")&&t<=12))?z[t]:R{},policy,log);
                    if((kind=="burst"||kind=="freeBurst")&&t==12)tail(s,policy,arm,kind,seed,cycles);
                    int d=t+3;
                    if(d!=16&&d!=32&&d!=33&&d!=34&&d!=64&&d!=128&&d!=129&&d!=130&&d!=256)continue;
                    Pair fork=s;Audit l=log;advance(fork,cue,policy,l);
                    for(int o:{0,1})totals[d][o].add(fork,o);
                    auto &v=logs[d];v.promote+=l.promote;v.hold+=l.hold;v.drop+=l.drop;
                }
            }
            for(auto &[d,arr]:totals)for(int o:{0,1}){
                auto v=arr[o];auto l=logs[d];
                out<<arm<<','<<kind<<','<<d<<','<<o<<','<<2*N<<','<<v.h<<','<<v.f<<','<<v.empty<<','<<v.ok<<','<<v.rev<<','<<v.distinct<<','<<v.live<<','<<v.L<<','<<setprecision(12)<<v.wide<<','<<l.promote<<','<<l.hold<<','<<l.drop<<'\n';
            }
        }
    }
}
