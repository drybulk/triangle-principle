#include <bits/stdc++.h>
#include "../policy.hpp"
using namespace std;
constexpr int N=29;
constexpr Law law{N,8,4,true,World};
int cnt(B x){return __builtin_popcountll(x);}
void step(State &s,B on,B off,const string &a){
    R i{};i[0]=on;EACH(j,off)i[j]=1;
    step51(s,N,i,a);
}
struct View{
    State h;B p,w;
    View(const State &s,int u,const string &a):h(s){
        step(h,u?bit(u):0,0,a);
        p=h.g.infer(law)[0]&~B(7);
        w=u?h.g.g[u]&~h.g.f[u]&~B(7):0;
        assert(!(w&~p));
    }
};
struct Follow{
    int now,kept,reborn,late,longer,read,vread;
    Follow(State h,B i,int u,B x,B vel,const string &pulse,const string &a){
        step(h,i,0,pulse);
        auto &g=h.g;
        now=bool(g.longer[u]&x);reborn=0;
        for(int j=1;j<=128;j++){
            bool old=g.g[u]&x;
            step(h,0,j==1?i:0,a);
            reborn|=!old&&bool(g.g[u]&x);
            if(j==8)kept=bool(g.g[u]&x);
        }
        late=bool(g.g[u]&x);longer=bool(g.longer[u]&x);
        auto w=View(h,u,a).w;
        read=bool(w&x);vread=bool(w&vel);
    }
    void write(ostream&o){o<<','<<now<<','<<kept<<','<<reborn<<','<<late<<','<<longer<<','<<read<<','<<vread;}
};
int main(){
 ofstream o("trace.csv"),c("counter.csv");
 o<<"policy,arm,seed,k,gap,u,tie,sensor,cancel,swap,G,L,W,P,offP,otherP,added,contrast,up,down\n";
 c<<"policy,arm,seed,k,gap,u,x,preG,preL,preW,idleL,idleG8,idleRe,idleG128,idleL128,idleW,idleWV,maskL,maskG8,maskRe,maskG128,maskL128,maskW,maskWV,internal,link,cutL,cutG8,cutRe,cutG128,cutL128,cutW,cutWV,scope\n";
 ifstream f("../../050/field/live.csv");string line;getline(f,line);
 string driver="sole";
 vector<string> arms={"pin","ttl128","hit","sole","cue","miss","absent","hitI","soleI","hitStrict","soleStrict","cueI","missUp","missDown","missI","absentUp","absentDown","absentI"};
 map<string,State> all;
 while(getline(f,line)){
    replace(line.begin(),line.end(),',',' ');istringstream s(line);
    int seed,k,gap,u,h;B p,q,idle,other;double d;array<B,8>e;
    s>>seed>>k>>gap>>u>>h>>p>>q;
    for(int j=0;j<8;j++)s>>d;
    s>>idle>>other;for(auto &v:e)s>>v;assert(s);
    if(!k)all.clear();
    int tie=cnt(p)==cnt(q);
    assert(u==(tie?1+(seed+k)%2:1+(cnt(p)>cnt(q))));
    for(const string &a:arms){
        State&st=all[a];Graph&g=st.g;
        View on(st,u,a),off(st,0,a),opp(st,3-u,a);
        if(a==driver){assert(on.p==(u==1?p:q));assert(opp.p==(u==1?q:p));}
        assert(!off.h.ext[0]);
        o<<driver<<','<<a<<','<<seed<<','<<k<<','<<gap<<','<<u<<','<<tie<<','<<e[0]<<','<<idle<<','<<other<<','<<(g.g[u]&~B(7))<<','<<(g.longer[u]&~B(7))<<','<<on.w<<','<<on.p<<','<<off.p<<','<<opp.p<<','<<(on.p&~off.p)<<','<<(on.p&~opp.p);
        // Evaluate one update on a fixed 050 state, or run the arm throughout.
        EACH(j,e[0]&idle){
            B x=bit(j),vel=e[0]&4095;
            auto trial=[&](const string &pulse,string scope){
                c<<driver<<','<<pulse<<','<<seed<<','<<k<<','<<gap<<','<<u<<','<<j<<','<<bool(g.g[u]&x)<<','<<bool(g.longer[u]&x)<<','<<bool(on.w&x);
                Follow(off.h,idle,u,x,vel,pulse,a).write(c);
                Follow(off.h,idle&~x,u,x,vel,pulse,a).write(c);
                c<<','<<bool(off.h.g.f[0]&bit(u))<<','<<bool(off.h.g.g[0]&bit(u));
                State z=off.h;z.g.f[0]&=~bit(u);
                Follow(z,idle,u,x,vel,pulse,a).write(c);
                c<<','<<scope<<'\n';
            };
            trial(a,"full");
            for(const auto &v:arms)if(v!=a && v.substr(0,a.size())==a)trial(v,"local");
        }
        int up=0,down=0;
        auto update=[&](B x,B y){
            R old=g.longer;
            step(st,x,y,a);
            for(int j=0;j<N;j++){up+=cnt(g.longer[j]&~old[j]);down+=cnt(old[j]&~g.longer[j]);}
        };
        update(bit(u),0); B prev=bit(u);
        for(int j=0;j<gap-1;j++){update(e[j],prev);prev=e[j];}
        assert(!prev);
        o<<','<<up<<','<<down<<'\n';
    }
 }
}
