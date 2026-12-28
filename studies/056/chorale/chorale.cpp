// Same clock, chords and scoring as study 052. All auxiliary graphs are evaluator controls.
#include <bits/stdc++.h>
#include "../policy.hpp"
using namespace std;
namespace {
int ct(B b){return __builtin_popcountll(b);}
int ct(const R& r){int n=0;for(B b:r)n+=ct(b);return n;}
const string names[]={"pin","ttl128","cueConfirm","missConfirm","absentConfirm"};
constexpr int K=11;
int law(int k){return k<5?k:(k-2)%3+2;}
struct Sample{
    int n=0,h=0;
    Sample(const Graph &g,B src,const R &i){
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
    long cap=0,G=0,L=0,C=0,n=0,h=0,up=0,down=0,confirm=0,full=0,ticks=0,extra=0,extraTicks=0;
    long gain=0,gainHit=0,lost=0,lostHit=0;
    double one=0,peak=0;
    void diff(const Graph &multi,const Graph &sole,B src,const R &i){
        EACH(j,src){
            B a=multi.g[j]&~sole.g[j],b=sole.g[j]&~multi.g[j];
            gain+=ct(a);gainHit+=ct(a&i[j]);lost+=ct(b);lostHit+=ct(b&i[j]);
        }
    }
    Pair p[4];
    void score(Sample x,Sample pin,Sample ttl,Sample sole,Sample multi){
        n+=x.n;h+=x.h;one+=x.rate();p[0].add(x,pin);p[1].add(x,ttl);p[2].add(x,sole);p[3].add(x,multi);
    }
    void tick(const Graph& old,const Graph& g,const R&i,int k,int m,Delta50 d){
        ++ticks;cap+=m*(m-1);int z=ct(g.g);G+=z;
        peak=max(peak,double(z)/(m*(m-1)));full+=z==m*(m-1);
        if(k>=5&&d.promote!=R{}){
            // Compare the same pre-state to the previous rule (052 for Multi, Multi for Both).
            auto copy=old;
            R strict=k>=8?step56(copy,m,i,names[law(k)]).promote:changes(project52(old),m,i,false,false).promote;
            int gain=ct(d.promote)-ct(strict);
            for(int j=0;j<m;j++)assert(!(strict[j]&~d.promote[j]));
            extra+=gain;extraTicks+=gain>0;
        }
        for(int j=0;j<m;j++){
            B was=old.longer[j]&old.derived[j],now=g.longer[j]&g.derived[j];
            C+=ct(now);L+=ct(g.longer[j]&~now);
            if(k<2)continue;
            B a=d.promote[j],b=d.demote[j];
            assert(!(a&~(old.derived[j]&~was&~i[j])));
            assert(!(b&~(was&~i[j])));
            assert((g.longer[j]&~now)==((old.longer[j]&~was)|(old.derived[j]&i[j])));
            assert(now==((was&~(i[j]|b))|a));
            assert(!(now&~g.g[j]));
            EACH(x,b)assert(g.life[j][x]==4 && (g.derived[j]&bit(x)));
            up+=ct(a);down+=ct(b);confirm+=ct(was&i[j]);
        }
    }
    void merge(const Row &v){
        cap+=v.cap;G+=v.G;L+=v.L;C+=v.C;n+=v.n;h+=v.h;up+=v.up;down+=v.down;confirm+=v.confirm;
        gain+=v.gain;gainHit+=v.gainHit;lost+=v.lost;lostHit+=v.lostHit;
        full+=v.full;one+=v.one;peak=max(peak,v.peak);ticks+=v.ticks;extra+=v.extra;extraTicks+=v.extraTicks;
        for(int j=0;j<4;j++){
            auto &a=p[j];auto &b=v.p[j];
            a.mine+=b.mine;a.base+=b.base;a.w+=b.w;a.t+=b.t;a.l+=b.l;
        }
    }
    void write(ostream&o,int id,int lap,int k)const{
        o<<id<<','<<lap<<','<<names[law(k)]<<(k>=8?"Both":k>=5?"Multi":"")<<','<<G<<','<<C<<','<<L<<','<<double(G)/cap<<','<<peak<<','<<full
         <<','<<n<<','<<h<<','<<one<<','<<up<<','<<down<<','<<confirm<<",0";
        for(auto v:p)o<<','<<v.mine<<','<<v.base<<','<<v.w<<','<<v.t<<','<<v.l;
        o<<','<<ticks<<','<<extra<<','<<extraTicks<<','<<gain<<','<<gainHit<<','<<lost<<','<<lostHit<<'\n';
    }
};
void same(const Graph &x,const Graph &y){
    assert(x.g==y.g&&x.f==y.f&&x.derived==y.derived&&x.longer==y.longer&&!memcmp(x.life,y.life,sizeof x.life));
}
}
int main(){
    ofstream out("chorale.csv"),by("songs.csv");
    for(auto o:{&out,&by})*o<<setprecision(12)<<"song,lap,arm,G,C,L,densityG,peak,fullTicks,n,h,one,D2C,C2D,C2L,O2L,pinEq,pinRef,pinW,pinT,pinL,ttlEq,ttlRef,ttlW,ttlT,ttlL,soleEq,soleRef,soleW,soleT,soleL,multiEq,multiRef,multiW,multiT,multiL,ticks,extra,extraTicks,gain,gainHit,lost,lostHit\n";
    int id,rate,n,T,songs=0,times=0,total=0;
    Row all[3][K];
    while(cin>>id>>rate>>n>>T){
        string label;for(int j=0;j<n;j++)cin>>label;
        vector<R> tape(T);vector<B> src(T);
        for(int t=0;t<T;t++){
            int k;cin>>k;while(k--){int e;cin>>e;tape[t][e/n]|=bit(e%n);}cin>>src[t];
        }
        if(rate!=4)continue;
        ++songs;
        Graph state[K],rollback[3][6];
        for(int lap=0;lap<3;lap++){
            B prev=0;Row rows[K];
            for(int t=0;t<T;t++){
                const R&i=tape[t];
                if(i!=R{}){
                    if(!lap){times++;total+=ct(i);}
                    Sample pin(state[0],prev,i),ttl(state[1],prev,i);
                    for(int k=0;k<K;k++)rows[k].score(Sample(state[k],prev,i),pin,ttl,Sample(state[law(k)],prev,i),Sample(state[k<2?k:law(k)+3],prev,i));
                    for(int k=5;k<K;k++)rows[k].diff(state[k],state[law(k)],prev,i);
                }
                if(src[t])prev=src[t];
                for(int k=0;k<K;k++){
                    auto &g=state[k];auto old=g;
                    auto d=k<5?step52(g,n,i,names[k]):k>=8?stepBoth56(g,n,i,names[law(k)]):step56(g,n,i,names[law(k)],true);
                    rows[k].tick(old,g,i,k,n,d);
                }
                for(int j=0;j<3;j++){
                    auto &r=rollback[j];auto &arm=names[j+2];
                    step56(r[0],n,i,arm,false);same(r[0],state[j+2]);
                    step56(r[1],n,i,arm,true,false,true);same(r[1],state[0]);
                    step56(r[2],n,i,arm,true,true,false);same(r[2],state[5]);
                    step56(r[3],n,i,arm,true,true,true,false);same(r[3],state[j+5]);
                    stepBoth56(r[4],n,i,arm,false,true);same(r[4],state[0]);
                    stepBoth56(r[5],n,i,arm,true,false);same(r[5],state[8]);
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
