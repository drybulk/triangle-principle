#include <bits/stdc++.h>
#include "../policy.hpp"
using namespace std;
constexpr int N=29;
constexpr Law law{N,8,4,true,World};
constexpr B audio=~B(4095);
int cnt(B x){return __builtin_popcountll(x);}
void step(Graph &g,B on,B off,string a){
    R i{};i[0]=on;EACH(j,off)i[j]=1;
    step50(g,N,i,a);
}
struct View{
    Graph h;B p,w;
    View(Graph g,int u,string a):h(g){
        step(h,u?bit(u):0,0,a);
        p=h.infer(law)[0]&~B(7);
        w=u?h.g[u]&~h.f[u]&~B(7):0;
        assert(!(w&~p));
    }
};
struct Follow{
    int now,kept,reborn,late,longer,read;
    Follow(Graph g,B i,int u,B x,string a){
        step(g,i,0,a);
        now=bool(g.longer[u]&x);reborn=0;
        for(int j=1;j<=128;j++){
            bool old=g.g[u]&x;
            step(g,0,j==1?i:0,a);
            reborn|=!old&&bool(g.g[u]&x);
            if(j==8)kept=bool(g.g[u]&x);
        }
        late=bool(g.g[u]&x);longer=bool(g.longer[u]&x);
        read=bool(View(g,u,a).w&x);
    }
    void write(ostream&o){o<<','<<now<<','<<kept<<','<<reborn<<','<<late<<','<<longer<<','<<read;}
};
int main(int argc,char**argv){
 ofstream o("trace.csv"),c("counter.csv");
 o<<"policy,arm,seed,k,gap,u,tie,sensor,cancel,swap,G,L,W,P,offP,otherP,added,contrast,up,down\n";
 c<<"policy,arm,seed,k,gap,u,x,preG,preL,preW,idleL,idleG8,idleRe,idleG128,idleL128,idleW,maskL,maskG8,maskRe,maskG128,maskL128,maskW,internal,link,cutL,cutG8,cutRe,cutG128,cutL128,cutW\n";
 for(int arg=1;arg<argc;arg++){
 string driver=argv[arg];
 ifstream f(driver+".csv");string line;getline(f,line);
 if(driver=="live")driver="sole";
 map<string,Graph> all;
 while(getline(f,line)){
    replace(line.begin(),line.end(),',',' ');istringstream s(line);
    int seed,k,gap,u,h;B p,q,idle,other;double d;array<B,8>e;
    s>>seed>>k>>gap>>u>>h>>p>>q;
    for(int j=0;j<8;j++)s>>d;
    s>>idle>>other;for(auto &v:e)s>>v;assert(s);
    if(!k)all.clear();
    int tie=cnt(p)==cnt(q);
    assert(u==(tie?1+(seed+k)%2:1+(cnt(p)>cnt(q))));
    for(string a:{"pin","ttl128","hit","sole","cue","miss","absent"}){
        Graph&g=all[a];
        View on(g,u,a),off(g,0,a),opp(g,3-u,a);
        if(a==driver){assert(on.p==(u==1?p:q));assert(opp.p==(u==1?q:p));}
        o<<driver<<','<<a<<','<<seed<<','<<k<<','<<gap<<','<<u<<','<<tie<<','<<e[0]<<','<<idle<<','<<other<<','<<(g.g[u]&~B(7))<<','<<(g.longer[u]&~B(7))<<','<<on.w<<','<<on.p<<','<<off.p<<','<<opp.p<<','<<(on.p&~off.p)<<','<<(on.p&~opp.p);
        EACH(j,e[0]&idle){
            B x=bit(j);
            c<<driver<<','<<a<<','<<seed<<','<<k<<','<<gap<<','<<u<<','<<j<<','<<bool(g.g[u]&x)<<','<<bool(g.longer[u]&x)<<','<<bool(on.w&x);
            Follow(off.h,idle,u,x,a).write(c);Follow(off.h,idle&~x,u,x,a).write(c);c<<','<<bool(off.h.f[0]&bit(u))<<','<<bool(off.h.g[0]&bit(u)); Graph z=off.h;z.f[0]&=~bit(u);Follow(z,idle,u,x,a).write(c);c<<'\n';
        }
        int up=0,down=0;
        auto update=[&](B x,B y){
            R old=g.longer;
            step(g,x,y,a);
            for(int j=0;j<N;j++){up+=cnt(g.longer[j]&~old[j]);down+=cnt(old[j]&~g.longer[j]);}
        };
        update(bit(u),0); B prev=bit(u);
        for(int j=0;j<gap-1;j++){update(e[j],prev);prev=e[j];}
        assert(!prev);
        o<<','<<up<<','<<down<<'\n';
    }
 }
 }
}
