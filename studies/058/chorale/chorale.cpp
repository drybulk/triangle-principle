// Read the same event stream as studies 052 and 057. All parallel state is evaluator-only.
#include <bits/stdc++.h>
#include "../policy.hpp"
using namespace std;
namespace {
int ct(B b){return __builtin_popcountll(b);}
int ct(const R& r){int n=0;for(B b:r)n+=ct(b);return n;}
const string names[]={"pin","cueConfirm","missConfirm","absentConfirm","ttl128"};
const string suffix[]={"","Dst","Src","Either","Any","Stop","DstStop","SrcStop","EitherStop","Local"};
constexpr int K=41;
int law(int k){return k==40?4:k%4;}
int clk(int k){return k==40?0:k/4;}
// 5 versus 4, 6..8 versus 1..3, 9 versus 8 (local gate versus global silence with incident TTL).
int contrast(int k){
    int a=clk(k);return a<5?k:(a==5?4:a==9?8:a-5)*4+law(k);
}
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
    long events=0,evFull=0,evG=0,evCap=0,evF=0,silentFresh=0,silentChanged=0,maskedFresh=0,maskedF=0,maskedDown=0;
    Pair p[4];
    void score(const Graph&g,const Graph&wall,Sample pin,Sample ttl,const Graph &ref,B src,const R&i){
        Sample x(g,src,i);
        n+=x.n;h+=x.h;one+=x.rate();p[0].add(x,pin);p[1].add(x,ttl);p[2].add(x,Sample(wall,src,i));p[3].add(x,Sample(ref,src,i));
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
        int c=clk(k);
        if(touched){
            events++;evG+=z;evCap+=m*(m-1);evFull+=z==m*(m-1);evF+=ct(g.f);
        }else{
            for(int a=0;a<m;a++)silentFresh+=ct(g.g[a]&~old.g[a]);
            silentChanged+=memcmp(&g,&old,sizeof g)!=0;
            if(c>=5)same(old,g);
        }
        if(c==9&&touched){
            auto alt=old;
            auto delta=step57(alt,m,i,names[law(k)],3);
            for(int a=0;a<m;a++){
                B pass=(touched&bit(a))?~B(0):touched;
                maskedFresh+=ct(alt.g[a]&~pass&~old.g[a]);
                maskedF+=ct((alt.f[a]^old.f[a])&~pass);
                maskedDown+=ct(delta.demote[a]&~pass);
                for(auto p:{&Graph::g,&Graph::f,&Graph::derived,&Graph::longer}){
                    assert((g.*p)[a]==(((old.*p)[a]&~pass)|((alt.*p)[a]&pass)));
                }
                for(int j=0;j<m;j++)assert(g.life[a][j]==((pass&bit(j))?alt:old).life[a][j]);
            }
        }
        for(int j=0;j<m;j++){
            B was=old.longer[j]&old.derived[j],now=g.longer[j]&g.derived[j];
            C+=ct(now);L+=ct(g.longer[j]&~now);
            if(k==40)continue;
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
                int local=c==9?3:c>=5?c-5:c;
                bool elapsed=c==0 || ((c==4||c==5)?bool(touched):(((local&1)&&(touched&bit(x))) || ((local&2)&&(touched&bit(j)))));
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
        events+=v.events;evFull+=v.evFull;evG+=v.evG;evCap+=v.evCap;evF+=v.evF;
        silentFresh+=v.silentFresh;silentChanged+=v.silentChanged;
        maskedFresh+=v.maskedFresh;maskedF+=v.maskedF;maskedDown+=v.maskedDown;
        for(int j=0;j<4;j++){
            auto &a=p[j];auto &b=v.p[j];
            a.mine+=b.mine;a.base+=b.base;a.w+=b.w;a.t+=b.t;a.l+=b.l;
        }
    }
    void write(ostream&o,int id,int lap,int k)const{
        o<<id<<','<<lap<<','<<names[law(k)]<<suffix[clk(k)]<<','<<G<<','<<C<<','<<L<<','<<double(G)/cap<<','<<peak<<','<<full
         <<','<<n<<','<<h<<','<<one<<','<<up<<','<<down<<','<<confirm<<",0";
        for(auto v:p)o<<','<<v.mine<<','<<v.base<<','<<v.w<<','<<v.t<<','<<v.l;
        o<<','<<ticks<<','<<held<<','<<heldTicks<<','<<dec<<','<<decTicks<<','<<expire<<','<<gain<<','<<gainHit<<','<<lost<<','<<lostHit
         <<','<<events<<','<<evFull<<','<<double(evG)/evCap<<','<<double(evF)/evCap<<','<<silentFresh<<','<<silentChanged
         <<','<<maskedFresh<<','<<maskedF<<','<<maskedDown<<'\n';
    }
};
}
int main(){
    ofstream out("chorale.csv"),by("songs.csv");
    for(auto o:{&out,&by})*o<<setprecision(12)<<"song,lap,arm,G,C,L,densityG,peak,fullTicks,n,h,one,D2C,C2D,C2L,O2L,pinEq,pinRef,pinW,pinT,pinL,ttlEq,ttlRef,ttlW,ttlT,ttlL,wallEq,wallRef,wallW,wallT,wallL,vsEq,vsRef,vsW,vsT,vsL,ticks,held,heldTicks,dec,decTicks,expire,gain,gainHit,lost,lostHit,events,eventFull,eventDensity,eventActive,silentFresh,silentChanged,maskedFresh,maskedF,maskedDown\n";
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
        Graph state[K],legacy[20],noUp[40],noDown[40],compressed[16];
        for(int lap=0;lap<3;lap++){
            B prev=0;Row rows[K];
            for(int t=0;t<T;t++){
                const R&i=tape[t];
                if(i!=R{}){
                    if(!lap){times++;total+=ct(i);}
                    Sample pin(state[0],prev,i),ttl(state[40],prev,i);
                    for(int k=0;k<K;k++)rows[k].score(state[k],state[k==40?k:law(k)],pin,ttl,state[contrast(k)],prev,i);
                }
                if(src[t])prev=src[t];
                for(int k=0;k<K;k++){
                    auto &g=state[k];auto old=g;
                    const string &arm=names[law(k)];
                    auto d=k==40?step52(g,n,i,arm):step58(g,n,i,arm,clk(k));
                    rows[k].tick(old,g,i,k,n,d);
                    if(k<20){
                        if(k<4)step52(legacy[k],n,i,arm);
                        else step57(legacy[k],n,i,arm,clk(k)==4?(i==R{}?1:0):clk(k));
                        same(g,legacy[k]);
                    }
                    if(clk(k)>=5&&clk(k)<=8){
                        auto &x=compressed[k-20];
                        if(i!=R{})step57(x,n,i,arm,clk(k)-5);
                        same(g,x);
                    }
                    if(k<40&&law(k)){
                        step58(noUp[k],n,i,arm,clk(k),false,true);same(noUp[k],state[k-law(k)]);
                        step58(noDown[k],n,i,arm,clk(k),true,false);same(noDown[k],state[k-law(k)+1]);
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
