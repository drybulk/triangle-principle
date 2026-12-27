#include <bits/stdc++.h>
#include "../047/policy.hpp"
using namespace std;
constexpr int n=8;
constexpr B A=6,S=120; // two action symbols 1..2 and four sensory symbols 3..6
constexpr Law law{n,8,4,true,World};
using Tape=vector<B>;
using Labels=array<int,4>;
Labels normal{3,4,5,6};
vector<string> policies={"world","pin","active","ttl128"};
int countB(B x){return __builtin_popcountll(x);}
void scene(Tape &t,int start,int u,int bg,int lag,string noise,Labels y=normal){
    t[start]|=bit(1+u);
    t[start+lag]|=bit(y[u]);
    if(noise!="none")t[start+(noise=="locked"?lag:0)]|=bit(y[2+bg]);
}
// No cause labels or trial clock. Each raw bit independently turns on and off.
R edges(B prev,B current,bool split){
    R i{};
    EACH(k,prev^current){
        int idle=split&&k>=3?7:0;
        if(current&bit(k))i[idle]|=bit(k);
        else i[k]|=bit(idle);
    }
    return i;
}
struct Trace{
    Graph g;
    int drops=0,ups=0,birth=0,regrow=0,read=0,internal=0;
    R last{};
    void tick(R i,const string &arm){
        R used{};auto p=g.infer(law,&used);
        Graph old=g;drops+=step47(g,n,i,arm);
        for(int u=0;u<n;u++){
            assert(!(u>=1&&u<=2&&(i[u]&S)));
            assert(!(u>=1&&u<=2&&(g.longer[u]&S)));
            ups+=countB(g.longer[u]&~old.longer[u]);
            if(u==1||u==2){
                B fresh=p[u]&~old.g[u]&S;
                birth+=countB(fresh);regrow+=countB(fresh&last[u]);
                read+=countB(used[u]&S);
                internal+=countB((p[u]&S)&old.g[u]);
                last[u]=old.g[u]&~g.g[u];
            }
        }
    }
};
struct Trial{
    B stored,via,output,unique,induced;
};
Trial probe(const Graph &g,const string &arm,int u){
    // The ordinary motor onset is the only new observation.
    Graph h=g;R onset=edges(0,bit(u),false);
    step47(h,n,onset,arm);
    R mult{};auto w=h.infer(law,nullptr,&mult);
    B via=h.g[u]&~h.f[u]&S; // actual XOR witnesses 0 -> u -> sensory
    assert(h.f[0]&bit(u));assert(!(via&~w[0]));
    auto base=g;step47(base,n,{},arm);
    B without=base.infer(law)[0];
    return {g.g[u]&S,via,w[0]&S,via&~mult[0],w[0]&S&~without};
}
struct Measure{
    int ntrial=0,hit=0,other=0,bg=0,alone=0,both=0,empty=0,diff=0;
    double one=0;
    void add(B u,B v,Labels y=normal){
        bool ok=true;diff+=u!=v;
        for(int j:{0,1}){
            B b=j?v:u;B a=bit(y[j]);ntrial++;
            hit+=!!(b&a);other+=!!(b&bit(y[1-j]));bg+=countB(b&(bit(y[2])|bit(y[3])));
            alone+=b==a;ok&=b==a;empty+=!b;
            if(b)one+=double(!!(b&a))/countB(b);
        }
        both+=ok;
    }
};
#ifndef RAW_LIB
int main(){
    ofstream out("raw.csv"),stats("activity.csv"),single("first.csv");
    out<<"arm,split,lag,noise,interval,laps,wait,readout,n,hit,opposite,background,only,both,empty,different,one\n";
    stats<<"arm,split,lag,noise,interval,laps,promotions,drops,birth,regrow,used,reactivated\n";
    single<<"arm,split,lag,noise,t,signalG,backgroundG,signalBirth,backgroundBirth,via,output,unique\n";
    vector<int> waits={0,1,2,3,4,5,8,16,128};
    for(auto arm:policies)for(bool split:{false,true})for(int lag:{0,1,2})
    for(string noise:{"none","locked","early"}){
        Trace f;Tape unit(17);scene(unit,0,0,0,lag,noise);
        for(int t=0;t<=16;t++){
            auto old=f.g.g[1];f.tick(edges(t?unit[t-1]:0,unit[t],split),arm);
            B v=f.g.g[1];auto q=probe(f.g,arm,1);
            single<<arm<<','<<split<<','<<lag<<','<<noise<<','<<t;
            for(B mask:{v&bit(3),v&bit(5),v&~old&bit(3),v&~old&bit(5),q.via&bit(3),q.output&bit(3),q.unique&bit(3)})single<<','<<!!mask;
            single<<'\n';
        }
        for(int gap:{5,9,17})for(int laps:{1,4}){
            array<int,4> order={0,1,2,3};array<long long,6> tot{};
            map<int,array<Measure,5>> data;
            do{
                Tape t((4*laps-1)*gap+lag+2);
                for(int k=0;k<4*laps;k++)scene(t,k*gap,order[k%4]/2,order[k%4]%2,lag,noise);
                Trace a;B prev=0;
                for(auto frame:t){a.tick(edges(prev,frame,split),arm);prev=frame;}
                assert(!prev);
                int k=0;
                for(int value:{a.ups,a.drops,a.birth,a.regrow,a.read,a.internal})tot[k++]+=value;
                int now=0;
                for(int w:waits){
                    while(now<w){a.tick({},arm);now++;}
                    auto u=probe(a.g,arm,1),v=probe(a.g,arm,2);
                    int j=0;
                    for(auto field:{&Trial::stored,&Trial::via,&Trial::output,&Trial::unique,&Trial::induced})
                        data[w][j++].add(u.*field,v.*field);
                }
            }while(next_permutation(order.begin(),order.end()));
            ostringstream tag;tag<<arm<<','<<split<<','<<lag<<','<<noise<<','<<gap<<','<<laps;
            stats<<tag.str();for(auto v:tot)stats<<','<<v;stats<<'\n';
            for(auto &[w,arr]:data){
                int j=0;
                for(string name:{"G","W","P","sole","added"}){
                    auto r=arr[j++];out<<tag.str()<<','<<w<<','<<name;
                    for(int v:{r.ntrial,r.hit,r.other,r.bg,r.alone,r.both,r.empty,r.diff})out<<','<<v;
                    out<<','<<setprecision(11)<<r.one<<'\n';
                }
            }
        }
    }
}
#endif
