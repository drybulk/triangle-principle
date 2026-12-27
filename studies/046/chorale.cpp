#include <bits/stdc++.h>
#include "policy.hpp"
using namespace std;
const vector<string> arms={"world","all","ttl128","pin","replace"};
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
int main(){
    ofstream o("chorale.csv");
    o<<setprecision(12)<<"song,lap,arm,capacity,sumG,sumL,densityG,densityL,peakFraction,fullSongs,peakL,endL,gainL,lostL,n,h,precision,one,budget,eq,worldEq,win,tie,loss\n";
    int id,rate,n,T,songs=0,targets=0,truth=0;
    ofstream z("chorale_ttl.csv");
    z<<setprecision(12)<<"song,lap,arm,budget,eq,ttlEq,win,tie,loss\n";
    auto compare=[&](const Stats& row,int song,int lap,int j){
        z<<song<<','<<lap+1<<','<<arms[j]<<','<<row.budget<<','<<row.eq<<','<<row.control<<','<<row.wins<<','<<row.ties<<','<<row.losses<<'\n';
    };
    const int k=arms.size();vector<vector<Stats>> ttl(3,vector<Stats>(k));vector<vector<Stats>> totals(3,vector<Stats>(k));
    while(cin>>id>>rate>>n>>T){
        string s;for(int i=0;i<n;i++)cin>>s;
        vector<R> tape(T);vector<B> src(T);
        for(int t=0;t<T;t++){
            int m;cin>>m;while(m--){int e;cin>>e;tape[t][e/n]|=bit(e%n);}
            cin>>src[t];
        }
        if(!rate)continue;
        assert(rate==4);songs++;vector<Graph> gs(k);
        for(int lap=0;lap<3;lap++){
            B prev=0;vector<Stats> rows(k),extra(k);
            for(int t=0;t<T;t++){
                const auto& I=tape[t];
                if(I!=R{}){
                    if(!lap){targets++;truth+=countEdges(I);}
                    Score base(gs[0],prev,I),longer(gs[2],prev,I);
                    for(int j=3;j<k;j++)extra[j].score(Score(gs[j],prev,I),longer);
                    for(int j=0;j<k;j++)rows[j].score(Score(gs[j],prev,I),base);
                }
                if(src[t])prev=src[t];
                for(int j=0;j<k;j++){
                    R old=gs[j].longer;step(gs[j],n,I,arms[j]);rows[j].track(n*(n-1),gs[j],old);
                }
            }
            for(int j=0;j<k;j++){
                if(j>=3){
                    extra[j].finish(gs[j]);ttl[lap][j].merge(extra[j]);compare(extra[j],id,lap,j);
                }
                rows[j].finish(gs[j]);rows[j].print(o,id,lap+1,arms[j]);totals[lap][j].merge(rows[j]);
            }
        }
    }
    assert(songs==60&&targets==4381&&truth==10990);
    auto& w=totals[0][0];
    assert(w.n==155107&&w.h==4963&&w.sumG==2426975&&w.sumL==109498&&w.prom==3221);
    for(int lap=0;lap<3;lap++)for(int j=0;j<k;j++)totals[lap][j].print(o,0,lap+1,arms[j]);
    for(int lap=0;lap<3;lap++)for(int j=3;j<k;j++)compare(ttl[lap][j],0,lap,j);
}
