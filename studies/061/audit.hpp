#pragma once
#include "../060/policy.hpp"
#include <bits/stdc++.h>
using namespace std;
static_assert(sizeof(Graph)==2880);
R pulse(B x){R r{};r[0]=x;EACH(b,x)r[b]=1;return r;}
void stepG(Graph&g,B x,int m,const string&arm="absentConfirm"){
    step60(g,39,pulse(x),arm,m);
}
B via(const Graph&g,int a,int y){
    B r=0;
    EACH(b,g.g[a])if((g.g[b]&bit(y))&&(bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(y))))r|=bit(b);
    return r;
}
bool has(const Graph&g){return g.longer[4]&g.derived[4]&32;}
bool openC(const Graph&g){return has(g)&&!(g.f[4]&32);}
struct Vote{
    int plus=0,minus=0,top=0,pick=0;
    bool operator==(const Vote&w)const{return tie(plus,minus,top,pick)==tie(w.plus,w.minus,w.top,w.pick);}
};
Vote vote(const Graph&g,int tie0,bool hide=false){
    Vote r;B p[5]{},longer=0;
    for(int a=1;a<=4;a++){
        p[a]=g.g[a]&~g.f[a]&96;
        if(hide&&a==4&&has(g))p[a]&=~B(32);
        longer|=p[a]&g.longer[a];
    }
    int best=-2;
    for(int j=0;j<4;j++){
        int a=1+(tie0+j)%4;
        B z=p[a]&(longer?g.longer[a]:~B(0));
        if(z&32)r.plus|=1<<(a-1);
        if(z&64)r.minus|=1<<(a-1);
        int s=bool(z&32)-int(bool(z&64));
        if(s>best){best=s;r.pick=a;r.top=0;}
        if(s==best)r.top|=1<<(a-1);
    }
    return r;
}
int pc(B v){return __builtin_popcountll(v);}
struct Obs{B x;int a,tie0;};
vector<Obs> load(string file){
    vector<Obs> r;ifstream f(file);string line;getline(f,line);
    while(getline(f,line)){
        string v[17];stringstream ss(line);
        for(auto&u:v)assert(getline(ss,u,','));
        r.push_back({stoull(v[14]),stoi(v[16]),stoi(v[15])});
    }
    return r;
}
