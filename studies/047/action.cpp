#include <bits/stdc++.h>
#include "policy.hpp"
using namespace std;
// 0,1 actions; 2,3,4 outcomes; 5,6 contacts; 7 common intermediate; 8 probe
constexpr int N=9, Q=8;
using Triple=array<int,3>;
const B outcomes=bit(2)|bit(3)|bit(4);
struct Run{
    Graph g; string law;
    int loss=0,ups=0;
    Run(string l):law(l){}
    void tick(int u=0,B v=0){
        R i{};i[u]=v;
        auto old=g.longer[u];loss+=step47(g,N,i,law);
        ups+=__builtin_popcountll(g.longer[u]&~old);
    }
    void pause(int n){while(n-->0)tick();}
    void teach(int m,int v,bool hide=false){
        tick(7,bit(v));tick(m,bit(7));tick();
        tick(m,hide?0:bit(v));pause(16);
    }
    void setup(Triple p,string kind){
        // Experience possible effects individually, never reveal which action yields which.
        if(kind=="direct"||kind=="only")return;
        for(int j=0;j<3;j++){
            int m=j==2?6:5;
            if(kind=="pooled")m=5;
            teach(m,p[j],kind=="noContact");
        }
    }
    void act(int u,int slot,int v,string kind){
        // The chosen action makes contact. Actual result follows after the blind inference.
        int m=kind=="pooled"?5:5+slot;
        if(kind=="only")tick(m,bit(v));
        tick(u,bit(m));tick();
        if(kind=="gap")tick();
        if(kind=="direct")tick(m,bit(v));
        if(kind=="relayOnly")tick(m,bit(v));
        else tick(u,kind=="hidden"?0:bit(v));
    }
    B test(int u,int d,bool late=false)const{
        Run t=*this;
        t.pause(d-3);
        t.tick(Q,bit(u));
        auto pre=t.g;
        assert(pre.g[Q]==bit(u));
        t.tick();
        B result=t.g.g[Q]&~bit(u);
        assert(result==(pre.g[u]&~pre.f[u]));
        if(late)assert(!(result&~outcomes));
        return result&outcomes;
    }
};
struct Row{
    int n=0,exact=0,co=0,exclusive=0,wrong=0,empty=0,both=0,lost=0,ups=0,pre=0,preOld=0;
    double pick=0;
    void add(const Run&r,Triple p,int phase,int lag,array<B,2> before){
        bool good=true;
        for(int u:{0,1}){
            B z=bit(p[2]),x=bit(p[u^(phase%2)]),y=outcomes^x^z;
            auto got=r.test(u,lag,lag>=128);
            n++;co+=!!(got&z);exclusive+=(got&(x|y))==x;wrong+=!!(got&y);
            empty+=!got;exact+=got==(x|z);good&=got==(x|z);
            pre+=before[u]==(x|z);preOld+=before[u]==(y|z);
            if(got)pick+=double(__builtin_popcountll(got&(x|z)))/__builtin_popcountll(got);
        }
        both+=good;lost+=r.loss;ups+=r.ups;
    }
};
#ifndef ACTION_LIB
int main(){
    ofstream f("action.csv");
    f<<"arm,kind,phase,delay,n,exact,both,stable,exclusive,wrong,empty,one,drops,promotions,before,beforeOld\n";
    for(string law:{"world","ttl128","pin","replace","active"})
    for(string kind:{"learn","gap","hidden","pooled","only","noContact","direct","relayOnly","fast","repeat"}){
        map<pair<int,int>,Row> table;
        Triple p={2,3,4};
        do{
            // all 24 permutations in each phase; same order in later phases
            array<int,4> order={0,1,2,3};
            do{
                Run r(law);r.setup(p,kind);
                for(int phase=0;phase<3;phase++){
                    array<B,2> pre{};
                    for(int u:{0,1})pre[u]=r.test(u,3);
                    for(int j=0;j<4;j++){
                        if(j)r.pause(kind=="fast"?0:16);
                        int u=order[j]/2,slot=order[j]%2;
                        int k=kind=="repeat"?0:phase%2;
                        int v=p[slot?2:u^k];
                        r.act(u,slot,v,kind);
                    }
                    for(int lag:{16,128,129,130,256})
                        table[{phase,lag}].add(r,p,kind=="repeat"?0:phase,lag,pre);
                    r.pause(16);
                }
            }while(next_permutation(order.begin(),order.end()));
        }while(next_permutation(p.begin(),p.end()));
        for(auto &[k,v]:table)
            f<<law<<','<<kind<<','<<k.first<<','<<k.second<<','<<v.n<<','<<v.exact<<','<<v.both<<','<<v.co<<','<<v.exclusive<<','<<v.wrong<<','<<v.empty<<','<<v.pick<<','<<v.lost<<','<<v.ups<<','<<v.pre<<','<<v.preOld<<'\n';
    }
}
#endif
