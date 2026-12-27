#include <bits/stdc++.h>
#include "../051/policy.hpp"
#include "policy.hpp"
using namespace std;
namespace {
int ct(B b){return __builtin_popcountll(b);}
int ct(const R& r){int n=0;for(B b:r)n+=ct(b);return n;}
const vector<string> names={"pin","ttl128","cue","miss","absent","cueEntry","missEntry","absentEntry",
                            "cueConfirm","missConfirm","absentConfirm","cueC","missC","absentC","repeatC"};
struct Sample{
    int n=0,h=0;
    Sample(const Graph&g,B src,const R&i){
        EACH(a,src){n+=ct(g.g[a]);h+=ct(g.g[a]&i[a]);}
    }
    double rate()const{return n?double(h)/n:0;}
};
struct Pair{
    double mine=0,base=0;
    int w=0,t=0,l=0;
    void add(Sample x,Sample y){
        int k=min(x.n,y.n);
        mine+=x.rate()*k;base+=y.rate()*k;
    }
    void finish(){if(mine>base+1e-8)w++;else if(base>mine+1e-8)l++;else t++;}
};
struct Row{
    long cap=0,G=0,L=0,C=0,n=0,h=0,up=0,down=0,confirm=0,repeat=0,full=0;
    double one=0,peak=0;
    Pair p[2];
    void tick(const Graph&old,const Graph&g,const R&i,int k,int nNodes,Delta50 d){
        cap+=nNodes*(nNodes-1);int z=ct(g.g);G+=z;
        peak=max(peak,double(z)/(nNodes*(nNodes-1)));full+=z==nNodes*(nNodes-1);
        for(int j=0;j<nNodes;j++){
            B was=old.longer[j]&old.derived[j],now=g.longer[j]&g.derived[j];
            B ord=old.g[j]&~old.longer[j]&~old.derived[j];
            C+=ct(now);L+=ct(g.longer[j]&~now);
            if(k<5)continue;
            B c2l=k>=8?was&i[j]:0;
            B o2l=k>=11?ord&i[j]:0;
            B l0=old.longer[j]&~was;
            B d2l=old.derived[j]&~was&i[j];
            B a=d.promote[j],b=d.demote[j];
            assert(!(a&~(old.derived[j]&~was&~i[j])));
            assert(!(b&~(was&~i[j])));
            assert((g.longer[j]&~now)==(l0|d2l|c2l|o2l));
            assert(now==((was&~(c2l|b))|a));
            assert(!(now&~g.g[j]));
            EACH(x,b)assert(g.life[j][x]==4 && (g.derived[j]&bit(x)));
            up+=ct(a);down+=ct(b);confirm+=ct(c2l);repeat+=ct(o2l);
        }
    }
    void score(Sample x,Sample pin,Sample ttl){
        n+=x.n;h+=x.h;one+=x.rate();p[0].add(x,pin);p[1].add(x,ttl);
    }
    void merge(const Row &v){
        cap+=v.cap;G+=v.G;L+=v.L;C+=v.C;n+=v.n;h+=v.h;up+=v.up;down+=v.down;confirm+=v.confirm;
        repeat+=v.repeat;full+=v.full;one+=v.one;peak=max(peak,v.peak);
        for(int j=0;j<2;j++){
            auto &a=p[j];auto &b=v.p[j];
            a.mine+=b.mine;a.base+=b.base;a.w+=b.w;a.t+=b.t;a.l+=b.l;
        }
    }
    void write(ostream&o,int id,int lap,int k)const{
        o<<id<<','<<lap<<','<<names[k]<<','<<G<<','<<C<<','<<L<<','<<double(G)/cap<<','<<peak<<','<<full
         <<','<<n<<','<<h<<','<<one<<','<<up<<','<<down<<','<<confirm<<','<<repeat;
        for(auto v:p)o<<','<<v.mine<<','<<v.base<<','<<v.w<<','<<v.t<<','<<v.l;
        o<<'\n';
    }
};
void verify(const Graph&g,State &ref,R&direct,int n,const R&i,string name){
    auto old=ref.g;
    step51(ref,n,i,name,&direct);
    auto&x=ref.g;
    assert(g.g==x.g&&g.f==x.f&&g.longer==x.longer&&!memcmp(g.life,x.life,sizeof g.life));
    for(int a=0;a<n;a++){
        direct[a]=(direct[a]|(i[a]&old.derived[a]))&x.longer[a];
        assert((g.derived[a]&~g.longer[a])==x.derived[a]);
        assert((g.longer[a]&~g.derived[a])==direct[a]);
    }
}
}
int main(){
    ofstream out("chorale.csv"),by("chorale_songs.csv");
    for(auto o:{&out,&by})*o<<setprecision(12)<<"song,lap,arm,G,C,L,densityG,peak,fullTicks,n,h,one,D2C,C2D,C2L,O2L,pinEq,pinRef,pinW,pinT,pinL,ttlEq,ttlRef,ttlW,ttlT,ttlL\n";
    int id,rate,n,T,songs=0,times=0,total=0,K=names.size();
    vector<vector<Row>> all(3,vector<Row>(K));
    while(cin>>id>>rate>>n>>T){
        string label;for(int j=0;j<n;j++)cin>>label;
        vector<R> tape(T);vector<B> src(T);
        for(int t=0;t<T;t++){
            int k;cin>>k;while(k--){int e;cin>>e;tape[t][e/n]|=bit(e%n);}cin>>src[t];
        }
        if(rate!=4)continue;
        ++songs;
        vector<Graph> state(K);array<Graph,4> rollback{};array<State,3> refs{};array<R,3> direct{};
        for(int lap=0;lap<3;lap++){
            B prev=0;vector<Row> rows(K);
            for(int t=0;t<T;t++){
                const R&i=tape[t];
                if(i!=R{}){
                    if(!lap){times++;total+=ct(i);}
                    Sample pin(state[0],prev,i),ttl(state[1],prev,i);
                    for(int k=0;k<K;k++)rows[k].score(Sample(state[k],prev,i),pin,ttl);
                }
                if(src[t])prev=src[t];
                for(int k=0;k<K;k++){
                    auto &g=state[k];auto old=g;Delta50 d{};
                    if(k<5)step50(g,n,i,names[k]);else d=step52(g,n,i,names[k],names[k]!="repeatC");
                    if(k>=5&&k<8)verify(g,refs[k-5],direct[k-5],n,i,names[k-3]);
                    rows[k].tick(old,g,i,k,n,d);
                }
                // Repeat-only pin, pin and two cue trajectories under single switches.
                for(int j=0;j<4;j++){
                    auto &v=rollback[j];
                    step52(v,n,i,j%2?"absentC":"missConfirm",j>=2,j<2);
                    const Graph &ref=state[array<int,4>{0,14,8,11}[j]];
                    assert(v.f==ref.f && v.g==ref.g && v.derived==ref.derived && v.longer==ref.longer &&
                           !memcmp(v.life,ref.life,sizeof v.life));
                }
            }
            for(int k=0;k<K;k++){
                for(auto &p:rows[k].p)p.finish();
                if(lap==2)rows[k].write(by,id,lap+1,k);
                all[lap][k].merge(rows[k]);
            }
        }
    }
    assert(songs==60&&times==4381&&total==10990);
    for(int lap=0;lap<3;lap++)for(int k=0;k<K;k++)all[lap][k].write(out,0,lap+1,k);
}
