#include <bits/stdc++.h>
#include "policy.hpp"
using namespace std;
const vector<string> arms={"world","all","ttl128","pin","replace","active"};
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
// Post-hoc only. No future observation enters the engine or the prediction scores.
struct Later{
    int budget=0,cells=0;
    double down=0,kept=0;
    void inspect(const Graph& g,const vector<R>& tape,int t,int n){
        if(t+32>=int(tape.size()))return;
        for(int u=0;u<n;u++)if(tape[t][u]){
            B old=g.longer[u]&~tape[t][u];
            B a=old&g.f[u],b=old&~g.f[u];
            int na=__builtin_popcountll(a),nb=__builtin_popcountll(b);
            if(!na||!nb)continue;
            int m=min(na,nb);B future=0;
            for(int j=t+1;j<=t+32;j++)future|=tape[j][u];
            cells++;budget+=m;
            down+=1.*m*__builtin_popcountll(a&future)/na;
            kept+=1.*m*__builtin_popcountll(b&future)/nb;
        }
    }
};
struct Activity{
    long long missed=0,eligible=0,lost=0,called=0,ticks=0;
    void count(const Graph& g,const R& I,int n){
        int changes=0;
        for(int u=0;u<n;u++)if(I[u]){
            B old=g.longer[u]&~I[u];
            missed+=__builtin_popcountll(old);
            changes+=__builtin_popcountll(old&g.f[u]);
        }
        ticks+=I!=R{};
        called+=changes>0;eligible+=changes;
    }
    void merge(const Activity& r){
        missed+=r.missed;eligible+=r.eligible;called+=r.called;ticks+=r.ticks;lost+=r.lost;
    }
    void print(ostream& o,int song,int lap,const Stats& pair)const{
        assert(lost==eligible);
        o<<song<<','<<lap+1<<','<<ticks<<','<<called<<','<<missed<<','<<lost<<','<<pair.budget<<','<<pair.eq<<','<<pair.control<<','<<pair.wins<<','<<pair.ties<<','<<pair.losses<<'\n';
    }
};
int main(){
    Later later[3];
    ofstream after("chorale_later.csv");
    after<<setprecision(12)<<"lap,cells,budget,dropSeen32,keepSeen32\n";
    ofstream pin("chorale_pin.csv");
    pin<<setprecision(12)<<"song,lap,targetTicks,dropTicks,allMissingL,droppedL,budget,activeEq,pinEq,win,tie,loss\n";
    Stats vsPin[3];Activity acts[3];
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
            Stats pair;Activity act;B prev=0;vector<Stats> rows(k),extra(k);
            for(int t=0;t<T;t++){
                const auto& I=tape[t];
                if(I!=R{}){
                    later[lap].inspect(gs.back(),tape,t,n);
                    if(!lap){targets++;truth+=countEdges(I);}
                    pair.score(Score(gs.back(),prev,I),Score(gs[3],prev,I));
                    Score base(gs[0],prev,I),longer(gs[2],prev,I);
                    for(int j=3;j<k;j++)extra[j].score(Score(gs[j],prev,I),longer);
                    for(int j=0;j<k;j++)rows[j].score(Score(gs[j],prev,I),base);
                }
                if(src[t])prev=src[t];
                for(int j=0;j<k;j++){
                    R old=gs[j].longer;
                    if(j==k-1)act.count(gs[j],I,n);
                    int lost=step47(gs[j],n,I,arms[j]);
                    if(j==k-1)act.lost+=lost;
                    rows[j].track(n*(n-1),gs[j],old);
                }
            }
            assert(act.lost==rows.back().lost);
            pair.finish(gs.back());act.print(pin,id,lap,pair);
            vsPin[lap].merge(pair);acts[lap].merge(act);
            for(int j=0;j<k;j++){
                if(j>=3){
                    extra[j].finish(gs[j]);ttl[lap][j].merge(extra[j]);compare(extra[j],id,lap,j);
                }
                rows[j].finish(gs[j]);rows[j].print(o,id,lap+1,arms[j]);totals[lap][j].merge(rows[j]);
            }
        }
    }
    for(int lap=0;lap<3;lap++)acts[lap].print(pin,0,lap,vsPin[lap]);
    for(int lap=0;lap<3;lap++){
        const Later& r=later[lap];
        after<<lap+1<<','<<r.cells<<','<<r.budget<<','<<r.down<<','<<r.kept<<'\n';
    }
    assert(songs==60&&targets==4381&&truth==10990);
    auto& w=totals[0][0];
    assert(w.n==155107&&w.h==4963&&w.sumG==2426975&&w.sumL==109498&&w.prom==3221);
    for(int lap=0;lap<3;lap++)for(int j=0;j<k;j++)totals[lap][j].print(o,0,lap+1,arms[j]);
    for(int lap=0;lap<3;lap++)for(int j=3;j<k;j++)compare(ttl[lap][j],0,lap,j);
}
