#include <bits/stdc++.h>
#include "policy.hpp"
using namespace std;
const vector<string> arms={"world","ttl128","pin","active","hit","sole"};
int countEdges(const R& g){
    int n=0;for(B v:g)n+=__builtin_popcountll(v);return n;
}
struct Score{
    int n=0,h=0;
    Score(const Graph &g, B src, const R& I){
        EACH(a,src){
            n+=__builtin_popcountll(g.g[a]);
            h+=__builtin_popcountll(g.g[a]&I[a]);
        }
    }
    double fraction()const{return n?1.*h/n:0;}
};
struct Stats{
    long long capacity=0,sumG=0,sumL=0,n=0,h=0,budget=0,prom=0,lost=0,endL=0;
    int peakL=0,full=0,wins=0,ties=0,losses=0;
    double eq=0,control=0,peak=0,one=0;
    void score(Score v,Score base){
        n+=v.n;h+=v.h;one+=v.fraction();
        int m=min(v.n,base.n);
        budget+=m;eq+=m*v.fraction();control+=m*base.fraction();
    }
    void track(int cap,const Graph &g,const R& old){
        int z=countEdges(g.g);
        capacity+=cap;sumG+=z;sumL+=countEdges(g.longer);
        peak=max(peak,1.*z/cap);peakL=max(peakL,countEdges(g.longer));
        for(int j=0;j<40;j++){
            assert(!(g.g[j]&bit(j))&&!(g.longer[j]&~g.g[j]));
            prom+=__builtin_popcountll(g.longer[j]&~old[j]);
            lost+=__builtin_popcountll(old[j]&~g.longer[j]);
        }
    }
    void finish(const Graph &g){
        endL+=countEdges(g.longer);full+=peak==1;
        if(eq>control+1e-8) wins++;else if(eq<control-1e-8)losses++;else ties++;
    }
    void merge(const Stats& r){
        capacity+=r.capacity;sumG+=r.sumG;sumL+=r.sumL;n+=r.n;h+=r.h;prom+=r.prom;lost+=r.lost;endL+=r.endL;
        budget+=r.budget;eq+=r.eq;control+=r.control;wins+=r.wins;ties+=r.ties;losses+=r.losses;
        full+=r.full;peak=max(peak,r.peak);peakL=max(peakL,r.peakL);one+=r.one;
    }
    void print(ostream& o,int id,int lap,string arm)const{
        o<<id<<','<<lap<<','<<arm<<','<<capacity<<','<<sumG<<','<<sumL<<','<<1.*sumG/capacity<<','<<1.*sumL/capacity<<','<<peak<<','<<full<<','<<peakL<<','<<endL<<','<<prom<<','<<lost<<','<<n<<','<<h<<','<<1.*h/n<<','<<one<<','<<budget<<','<<eq<<','<<control<<','<<wins<<','<<ties<<','<<losses<<'\n';
    }
};
// Evaluation only. Enumerate all possible intermediates for each observed conclusion.
struct Promotion {
    int targets=0, fired=0, extra=0, extraFirst=0, extraSecond=0, never=0, fullTicks=0;
    int works=0, disabled=0;
    void check(const Graph &before, const Graph &after,const R& I,const R& expected,
               const R& ever,int n,bool sole){
        R first{},second{},both{};
        for(int u=0;u<n;u++)EACH(v,I[u]){
            int paths=0;
            for(int m=0;m<n;m++){
                if(!(before.g[u]&bit(m)) || !(before.g[m]&bit(v))) continue;
                if(bool(before.f[u]&bit(m))==bool(before.f[m]&bit(v))) continue;
                paths++;
            }
            if(!paths || (sole && paths!=1)) continue;
            for(int m=0;m<n;m++){
                if(!(before.g[u]&bit(m)) || !(before.g[m]&bit(v))) continue;
                if(bool(before.f[u]&bit(m))==bool(before.f[m]&bit(v))) continue;
                first[u]|=bit(m);second[m]|=bit(v);
            }
        }
        for(int a=0;a<n;a++){
            first[a]&=before.derived[a]&~I[a];second[a]&=before.derived[a]&~I[a];
            both[a]=first[a]|second[a];
            assert((after.longer[a]&~before.longer[a])==((before.derived[a]&I[a])|both[a]));
            assert(!(after.derived[a]&after.longer[a]));
            never+=__builtin_popcountll(both[a]&~ever[a]);
        }
        assert(both==expected);
        extra+=countEdges(both);extraFirst+=countEdges(first);extraSecond+=countEdges(second);
        fired+=both!=R{};targets+=I!=R{};fullTicks+=countEdges(after.g)==n*(n-1);
    }
    void merge(const Promotion& v){
        targets+=v.targets;fired+=v.fired;extra+=v.extra;
        extraFirst+=v.extraFirst;extraSecond+=v.extraSecond;never+=v.never;fullTicks+=v.fullTicks;
        works+=v.works;disabled+=v.disabled;
    }
    void print(ostream& o,int id,int lap,string arm,const Stats& s)const{
        o<<id<<','<<lap<<','<<arm<<','<<targets<<','<<fired<<','<<extra<<','<<extraFirst<<','<<extraSecond<<','<<never<<','<<fullTicks<<','<<works<<','<<disabled<<','<<s.budget<<','<<s.eq<<','<<s.control<<','<<s.wins<<','<<s.ties<<','<<s.losses<<'\n';
    }
};
int main(){
    ofstream o("chorale.csv"),p("chorale_pin.csv"),t("chorale_ttl.csv");
    o<<setprecision(12)<<"song,lap,arm,capacity,sumG,sumL,densityG,densityL,peakFraction,fullSongs,peakL,endL,gainL,lostL,n,h,precision,one,budget,eq,worldEq,win,tie,loss\n";
    p<<setprecision(12)<<"song,lap,arm,targets,fired,extra,first,second,never,fullTicks,songsOn,songsOff,budget,eq,pinEq,win,tie,loss\n";
    t<<setprecision(12)<<"song,lap,arm,budget,eq,ttlEq,win,tie,loss\n";
    auto compare=[&](const Stats& r,int id,int lap,int j){
        t<<id<<','<<lap<<','<<arms[j]<<','<<r.budget<<','<<r.eq<<','<<r.control<<','<<r.wins<<','<<r.ties<<','<<r.losses<<'\n';
    };
    const int k=arms.size();
    using Table=vector<vector<Stats>>;
    Table total(3,vector<Stats>(k)),ttl(3,vector<Stats>(k)),pin(3,vector<Stats>(k));
    vector<vector<Promotion>> overall(3,vector<Promotion>(k));
    int id,rate,n,T,songs=0,targets=0,truth=0;
    while(cin>>id>>rate>>n>>T){
        string s;for(int i=0;i<n;i++)cin>>s;
        vector<R> tape(T);vector<B> src(T);R ever{};
        for(int t=0;t<T;t++){
            int m;cin>>m;while(m--){int e;cin>>e;tape[t][e/n]|=bit(e%n);ever[e/n]|=bit(e%n);}
            cin>>src[t];
        }
        if(!rate)continue;
        assert(rate==4);songs++;vector<Graph> gs(k);
        for(int lap=0;lap<3;lap++){
            B prev=0;vector<Stats> row(k),longer(k),same(k);
            vector<Promotion> marks(k);
            for(int i=0;i<T;i++){
                const auto &I=tape[i];
                if(I!=R{}){
                    if(!lap){targets++;truth+=countEdges(I);}
                    Score base(gs[0],prev,I),h(gs[1],prev,I),keep(gs[2],prev,I);
                    for(int j=0;j<k;j++){
                        Score v(gs[j],prev,I);
                        row[j].score(v,base);longer[j].score(v,h);same[j].score(v,keep);
                    }
                }
                if(src[i])prev=src[i];
                for(int j=0;j<k;j++){
                    auto old=gs[j];
                    auto m=step49(gs[j],n,I,arms[j]);
                    row[j].track(n*(n-1),gs[j],old.longer);
                    if(j>=4)marks[j].check(old,gs[j],I,m,ever,n,arms[j]=="sole");
                }
            }
            for(int j=0;j<k;j++){
                row[j].finish(gs[j]);longer[j].finish(gs[j]);same[j].finish(gs[j]);
                total[lap][j].merge(row[j]);ttl[lap][j].merge(longer[j]);pin[lap][j].merge(same[j]);
                row[j].print(o,id,lap+1,arms[j]);compare(longer[j],id,lap+1,j);
                if(j>=4){
                    marks[j].works=marks[j].fired>0;marks[j].disabled=!marks[j].works;
                    marks[j].print(p,id,lap+1,arms[j],same[j]);overall[lap][j].merge(marks[j]);
                }
            }
        }
    }
    assert(songs==60&&targets==4381&&truth==10990);
    for(int lap=0;lap<3;lap++)for(int j=0;j<k;j++){
        total[lap][j].print(o,0,lap+1,arms[j]);compare(ttl[lap][j],0,lap+1,j);
        if(j>=4)overall[lap][j].print(p,0,lap+1,arms[j],pin[lap][j]);
    }
}
