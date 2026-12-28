// Read the same event stream as study 052. All parallel state is evaluator-only.
#include <bits/stdc++.h>
#include "../policy.hpp"
using namespace std;
namespace {
int ct(B b){return __builtin_popcountll(b);}
int ct(const R& r){int n=0;for(B b:r)n+=ct(b);return n;}
const string names[]={"pin","cueConfirm","missConfirm","absentConfirm","ttl128"};
const string suffix[]={"","Dst","Src","Either","Any"};
constexpr int K=21;
int law(int k){return k==20?4:k%4;}
int clk(int k){return k==20?0:k/4;}
// Extra evaluator control: freeze only on empty external input.
int applied(int k,const R &i){return clk(k)==4?(i==R{}?1:0):clk(k);}
void same(const Graph &x,const Graph &y){
    assert(x.g==y.g&&x.f==y.f&&x.derived==y.derived&&x.longer==y.longer&&!memcmp(x.life,y.life,sizeof x.life));
}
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
    long cap=0,G=0,L=0,C=0,n=0,h=0,up=0,down=0,confirm=0,full=0,ticks=0;
    long held=0,heldTicks=0,dec=0,decTicks=0,expire=0;
    long gain=0,gainHit=0,lost=0,lostHit=0;
    double one=0,peak=0;
    Pair p[3];
    void score(const Graph&g,const Graph&wall,Sample pin,Sample ttl,B src,const R&i){
        Sample x(g,src,i);
        n+=x.n;h+=x.h;one+=x.rate();p[0].add(x,pin);p[1].add(x,ttl);p[2].add(x,Sample(wall,src,i));
        EACH(j,src){
            B a=g.g[j]&~wall.g[j],b=wall.g[j]&~g.g[j];
            gain+=ct(a);gainHit+=ct(a&i[j]);lost+=ct(b);lostHit+=ct(b&i[j]);
        }
    }
    void tick(const Graph& old,const Graph& g,const R&i,int k,int m,Delta50 d){
        ++ticks;cap+=m*(m-1);int z=ct(g.g);G+=z;
        peak=max(peak,double(z)/(m*(m-1)));full+=z==m*(m-1);
        B touched=0;
        for(int j=0;j<m;j++)if(i[j])touched|=i[j]|bit(j);
        long hold0=held,dec0=dec;
        for(int j=0;j<m;j++){
            B was=old.longer[j]&old.derived[j],now=g.longer[j]&g.derived[j];
            C+=ct(now);L+=ct(g.longer[j]&~now);
            if(k==20)continue;
            B a=d.promote[j],b=d.demote[j];
            assert(!(a&~(old.derived[j]&~was&~i[j])));
            assert(!(b&~(was&~i[j])));
            assert((g.longer[j]&~now)==((old.longer[j]&~was)|(old.derived[j]&i[j])));
            assert(now==((was&~(i[j]|b))|a));
            assert(!(now&~g.g[j]));
            EACH(x,b)assert(g.life[j][x]==4 && (g.derived[j]&bit(x)));
            up+=ct(a);down+=ct(b);confirm+=ct(was&i[j]);
            // Check every old O/D with no direct refresh or promotion.
            EACH(x,old.g[j]&~(old.longer[j]|i[j]|a)){
                bool elapsed=clk(k)==4?bool(touched):(!clk(k) || ((clk(k)&1)&&(touched&bit(x))) || ((clk(k)&2)&&(touched&bit(j))));
                int after=int(old.life[j][x])-elapsed;
                assert(after>=0&&g.life[j][x]==after&&bool(g.g[j]&bit(x))==bool(after));
                held+=!elapsed;dec+=elapsed;expire+=!after;
            }
        }
        heldTicks+=held>hold0;decTicks+=dec>dec0;
    }
    void merge(const Row &v){
        cap+=v.cap;G+=v.G;L+=v.L;C+=v.C;n+=v.n;h+=v.h;up+=v.up;down+=v.down;confirm+=v.confirm;
        gain+=v.gain;gainHit+=v.gainHit;lost+=v.lost;lostHit+=v.lostHit;
        full+=v.full;one+=v.one;peak=max(peak,v.peak);ticks+=v.ticks;
        held+=v.held;heldTicks+=v.heldTicks;dec+=v.dec;decTicks+=v.decTicks;expire+=v.expire;
        for(int j=0;j<3;j++){
            auto &a=p[j];auto &b=v.p[j];
            a.mine+=b.mine;a.base+=b.base;a.w+=b.w;a.t+=b.t;a.l+=b.l;
        }
    }
    void write(ostream&o,int id,int lap,int k)const{
        o<<id<<','<<lap<<','<<names[law(k)]<<suffix[clk(k)]<<','<<G<<','<<C<<','<<L<<','<<double(G)/cap<<','<<peak<<','<<full
         <<','<<n<<','<<h<<','<<one<<','<<up<<','<<down<<','<<confirm<<",0";
        for(auto v:p)o<<','<<v.mine<<','<<v.base<<','<<v.w<<','<<v.t<<','<<v.l;
        o<<','<<ticks<<','<<held<<','<<heldTicks<<','<<dec<<','<<decTicks<<','<<expire<<','<<gain<<','<<gainHit<<','<<lost<<','<<lostHit<<'\n';
    }
};
}
int main(){
    ofstream out("chorale.csv"),by("songs.csv");
    for(auto o:{&out,&by})*o<<setprecision(12)<<"song,lap,arm,G,C,L,densityG,peak,fullTicks,n,h,one,D2C,C2D,C2L,O2L,pinEq,pinRef,pinW,pinT,pinL,ttlEq,ttlRef,ttlW,ttlT,ttlL,wallEq,wallRef,wallW,wallT,wallL,ticks,held,heldTicks,dec,decTicks,expire,gain,gainHit,lost,lostHit\n";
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
        Graph state[K],legacy[4],noUp[20],noDown[20];
        for(int lap=0;lap<3;lap++){
            B prev=0;Row rows[K];
            for(int t=0;t<T;t++){
                const R&i=tape[t];
                if(i!=R{}){
                    if(!lap){times++;total+=ct(i);}
                    Sample pin(state[0],prev,i),ttl(state[20],prev,i);
                    for(int k=0;k<K;k++)rows[k].score(state[k],state[k==20?k:law(k)],pin,ttl,prev,i);
                }
                if(src[t])prev=src[t];
                for(int k=0;k<K;k++){
                    auto &g=state[k];auto old=g;
                    const string &arm=names[law(k)];
                    auto d=k==20?step52(g,n,i,arm):step57(g,n,i,arm,applied(k,i));
                    rows[k].tick(old,g,i,k,n,d);
                    if(k<4){step52(legacy[k],n,i,arm);same(g,legacy[k]);}
                    if(k<20&&law(k)){
                        step57(noUp[k],n,i,arm,applied(k,i),false,true);same(noUp[k],state[k-law(k)]);
                        step57(noDown[k],n,i,arm,applied(k,i),true,false);same(noDown[k],state[k-law(k)+1]);
                    }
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
