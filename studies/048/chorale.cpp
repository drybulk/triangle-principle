#include <bits/stdc++.h>
#include "../047/policy.hpp"
using namespace std;
int pop(B x){return __builtin_popcountll(x);}
int sizeR(const R& r){int n=0;for(B x:r)n+=pop(x);return n;}
struct Pick{
    int n=0,h=0;
    Pick(const Graph&g,B src,const R&i){
        EACH(u,src){n+=pop(g.g[u]);h+=pop(g.g[u]&i[u]);}
    }
    double ratio()const{return n?double(h)/n:0;}
};
struct Matched{
    int cells=0,budget=0;
    double eq=0,ref=0;
    void add(Pick l,Pick r){
        int k=min(l.n,r.n);budget+=k;cells+=k>0;
        eq+=k*l.ratio();ref+=k*r.ratio();
    }
    void write(ostream &f)const{f<<','<<cells<<','<<budget<<','<<eq<<','<<ref;}
};
struct Compare:Matched{
    int n=0,h=0,drops=0,wins=0,losses=0,ties=0;
    double one=0;
    void merge(const Compare&x){
        n+=x.n;h+=x.h;drops+=x.drops;one+=x.one;
        budget+=x.budget;cells+=x.cells;eq+=x.eq;ref+=x.ref;
        if(x.eq>x.ref+1e-8)wins++;else if(x.eq<x.ref-1e-8)losses++;else ties++;
    }
    void emit(int lap,string arm,string base,ostream& f)const{
        f<<lap<<','<<arm<<','<<base<<','<<drops<<','<<n<<','<<h<<','<<one;
        write(f);f<<','<<wins<<','<<ties<<','<<losses<<'\n';
    }
};
constexpr int I=1,W=2,BOTH=4,ALL=7,TTL=8;
const string names[]={"pin","I","W","I+W","both","I+both","W+both","active","ttl128"};
// Replay a selective intervention from the actual source of F. No attribution tag in Graph.
int origin(const R& i,const R&p,int u,B v){
    if(i[u]&bit(v))return (p[u]&bit(v))?BOTH:I;
    assert(p[u]&bit(v));return W;
}
struct Arm{
    Graph g;R priorP{};
    int stepMask(int mask,const R& i,const R& prev,int n){
        if(mask==TTL){step47(g,n,i,"ttl128");return 0;}
        R p=g.infer({n,8,4,true,World});
        R drop{};
        for(int u=0;u<n;u++)if(i[u]){
            EACH(v,g.longer[u]&g.f[u]&~i[u]){
                int kind=origin(prev,priorP,u,v);
                if(kind&mask)drop[u]|=bit(v);
            }
        }
        if(mask==ALL){
            R L=g.longer;
            int r=step47(g,n,i,"active");assert(r==sizeR(drop));
            for(int u=0;u<n;u++)assert(drop[u]==(L[u]&~g.longer[u]));
        }else{
            step47(g,n,i,"pin");
            for(int u=0;u<n;u++)if(drop[u]){
                g.longer[u]&=~drop[u];
                EACH(v,drop[u])g.life[u][v]=8;
            }
        }
        priorP=p;
        return sizeR(drop);
    }
};
struct Cut:Matched{
    int n=0,full=0,seen=0,newL=0,direct=0,saved=0,missing=0,
        anySaved=0,anyMissing=0,better=0,worse=0,span=0,sameG=0;
    void run(const vector<Graph>&s,const vector<R>& tape,const vector<B>& src,int nodes,int t,int u,int v,bool fresh){
        int end=min(t+32,int(tape.size())-1);n++;span+=end-t;
        newL+=fresh;full+=end-t==32;
        Graph fork=s[t+1];assert(fork.life[u][v]==8&&!(fork.longer[u]&bit(v)));
        fork.longer[u]|=bit(v);fork.life[u][v]=32;
        bool seenNow=false,save=false,miss=false,stable=true;
        double d=0;
        for(int j=t+1;j<=end;j++){
            const R&i=tape[j];seenNow|=bool(i[u]&bit(v));
            const Graph&b=s[j];stable&=b.g==fork.g;
            if(i!=R{}){
                Pick l(fork,src[j],i),r(b,src[j],i);add(l,r);
                d+=min(l.n,r.n)*(l.ratio()-r.ratio());
                EACH(a,src[j]){
                    B newOnly=i[a]&fork.g[a]&~b.g[a],oldOnly=i[a]&~fork.g[a]&b.g[a];
                    saved+=pop(newOnly);missing+=pop(oldOnly);
                    direct+=(a==B(u))&&bool(newOnly&bit(v));
                    save|=newOnly!=0;miss|=oldOnly!=0;
                }
            }
            step47(fork,nodes,i,"active");
        }
        anySaved+=save;anyMissing+=miss;sameG+=stable;
        seen+=(end-t==32&&seenNow);better+=d>1e-8;worse+=d< -1e-8;
    }
    void emit(string kind,ostream&f)const{
        f<<kind<<','<<n<<','<<newL<<','<<full<<','<<seen<<','<<span<<','<<sameG<<','<<saved<<','<<missing<<','<<direct<<','<<anySaved<<','<<anyMissing<<','<<better<<','<<worse;
        write(f);f<<'\n';
    }
};
int main(){
    ofstream f("chorale.csv"),cf("chorale_cut.csv"),lf("chorale_later.csv");
    f<<setprecision(14)<<"lap,arm,base,drops,n,h,one,cells,budget,eq,ref,win,tie,loss\n";
    cf<<setprecision(14)<<"origin,n,newL,complete32,seen32,span,sameG,restoreHits,activeHits,directRestoreHits,anyRestoreHit,anyActiveHit,restoreWin,activeWin,cells,budget,restoreEq,activeEq\n";
    lf<<setprecision(14)<<"left,right,cells,budget,leftSeen,rightSeen\n";
    Compare totals[3][9][9]{};Cut cuts[8]{},complete[8]{};Matched later[8][8]{};
    int id,rate,n,T,songs=0;
    int wOnly=0,prevObs=0,wCurrent=0,wNeeds=0,adj=0,sameSrc=0,obsElse=0;
    ofstream trigger("chorale_trigger.csv");
    trigger<<"prevObsOnMissingL,adjacent,sameSource,prevObsNoLonger,WOnly,usesInput,requiresInput\n";
    while(cin>>id>>rate>>n>>T){
        string s;for(int j=0;j<n;j++)cin>>s;
        vector<R> tape(T);vector<B> src(T);B pred=0;
        for(int t=0;t<T;t++){
            int m;cin>>m;while(m--){int e;cin>>e;tape[t][e/n]|=bit(e%n);}
            src[t]=pred;B sound;cin>>sound;if(sound)pred=sound;
        }
        if(!rate)continue;
        assert(rate==4);songs++;
        Arm a[9]{}; R prev{},fresh{},priorWitness{},priorOnly{};
        vector<Graph> pre(T+1);vector<array<int,5>> audit;
        for(int lap=0;lap<3;lap++){
            Compare rows[9][9]{};
            for(int t=0;t<T;t++){
                const R& i=tape[t];const Graph &g=a[ALL].g;
                if(i!=R{}){
                    for(int j=0;j<=TTL;j++){
                        Pick p(a[j].g,src[t],i);
                        for(int k:{0,ALL,TTL}){
                            Compare &q=rows[j][k];
                            q.n+=p.n;q.h+=p.h;q.one+=p.ratio();q.add(p,Pick(a[k].g,src[t],i));
                        }
                    }
                }
                if(lap==2){
                    pre[t]=g;
                    if(i!=R{}&&prev!=R{})adj++;
                    for(int u=0;u<n;u++)if(i[u]&&prev[u]){
                        sameSrc++;
                        prevObs+=pop(prev[u]&~i[u]&g.longer[u]);
                        obsElse+=pop(prev[u]&~i[u]&~g.longer[u]);
                    }
                    for(int u=0;u<n;u++)if(i[u]){
                        B old=g.longer[u]&~i[u],down=old&g.f[u];B by[8]{};
                        by[0]=old&~g.f[u];by[ALL]=down;
                        EACH(v,down){
                            int kind=origin(prev,a[ALL].priorP,u,v);by[kind]|=bit(v);
                            audit.push_back({t,u,int(v),kind,int(bool(fresh[u]&bit(v)))});
                            if(kind==W){
                                wOnly++;wCurrent+=!!(priorWitness[u]&bit(v));
                                wNeeds+=!!(priorOnly[u]&bit(v));
                            }
                        }
                        if(t+32<T){
                            B z=0;for(int j=t+1;j<=t+32;j++)z|=tape[j][u];
                            for(int l:{I,W,BOTH,ALL})for(int r:{0,I,W,BOTH})if(l!=r&&(l!=ALL||!r)){
                                R window{};window[u]=z;
                                Graph left{},right{};left.g[u]=by[l];right.g[u]=by[r];
                                later[l][r].add(Pick(left,bit(u),window),Pick(right,bit(u),window));
                            }
                        }
                    }
                }
                // At t we can mark witnesses of W_t that use I_(t-1) as an active premise.
                priorWitness={};R without{};
                for(int u=0;u<n;u++)EACH(v,g.g[u]){
                    B z=(g.f[u]&bit(v)?g.g[v]^g.f[v]:g.f[v])&~bit(u);
                    B byInput=prev[u]&bit(v)?z:(z&prev[v]);
                    priorWitness[u]|=byInput;without[u]|=z&~byInput;
                }
                for(int u=0;u<n;u++)priorOnly[u]=priorWitness[u]&~without[u];
                R old=g.longer;
                for(int j=0;j<=TTL;j++){
                    int lost=a[j].stepMask(j,i,prev,n);
                    for(int k:{0,ALL,TTL})rows[j][k].drops+=lost;
                }
                for(int u=0;u<n;u++)fresh[u]=g.longer[u]&~old[u];
                prev=i;
            }
            for(int j=0;j<=TTL;j++)for(int k:{0,ALL,TTL})totals[lap][j][k].merge(rows[j][k]);
        }
        pre[T]=a[ALL].g;
        for(auto [t,u,v,kind,newL]:audit)for(int group:{kind,ALL}){
            cuts[group].run(pre,tape,src,n,t,u,v,newL);
            if(t+32<T)complete[group].run(pre,tape,src,n,t,u,v,newL);
        }
    }
    trigger<<prevObs<<','<<adj<<','<<sameSrc<<','<<obsElse<<','<<wOnly<<','<<wCurrent<<','<<wNeeds<<'\n';
    assert(prevObs==cuts[I].n+cuts[BOTH].n&&wOnly==cuts[W].n);
    assert(songs==60&&cuts[ALL].n==4662&&later[ALL][0].budget==431);
    assert(totals[2][ALL][TTL].h==8810&&totals[2][ALL][TTL].wins==13);
    for(int lap=0;lap<3;lap++)for(int j=0;j<=TTL;j++)for(int k:{0,ALL,TTL})totals[lap][j][k].emit(lap+1,names[j],names[k],f);
    for(int l:{I,W,BOTH,ALL}){
        cuts[l].emit(names[l],cf);complete[l].emit(names[l]+"_complete",cf);
        for(int r:{0,I,W,BOTH})if(l!=r&&(l!=ALL||!r)){
            lf<<names[l]<<','<<(r?names[r]:"inactive");later[l][r].write(lf);lf<<'\n';
        }
    }
}
