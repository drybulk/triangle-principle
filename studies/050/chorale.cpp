#include <bits/stdc++.h>
#include "policy.hpp"
using namespace std;

namespace {
constexpr int K=7;
const array<string,K> arms={"pin","ttl128","hit","sole","cue","miss","absent"};
int sizeR(const R& r) {
    int z=0;
    for(B b:r) z+=__builtin_popcountll(b);
    return z;
}
// Independent enumeration on input-bearing ticks. No evaluation state is read by step50.
void audit(const Graph& g,const Graph& next,const R& i,const R& extra,int n,const string& arm) {
    R up{},down{};
    for(int a=0;a<n;a++)if(i[a]){
        for(int c=0;c<n;c++)if(a!=c){
            int unique=-1,paths=0;
            for(int b=0;b<n;b++){
                if(!(g.g[a]&bit(b))||!(g.g[b]&bit(c)))continue;
                bool f=g.f[a]&bit(b),s=g.f[b]&bit(c);
                if(f!=s){paths++;unique=b;}
                if(!(g.longer[b]&bit(c)) || (i[b]&bit(c)))continue;
                if(arm=="miss"&&f&&!s&&!(i[a]&bit(c)))down[b]|=bit(c);
                if(arm=="absent"&&!f&&(i[a]&bit(c)))down[b]|=bit(c);
            }
            if(paths==1 && (i[a]&bit(c)) && (g.f[a]&bit(unique)) &&
                (g.derived[unique]&bit(c)) && !(i[unique]&bit(c)))up[unique]|=bit(c);
        }
    }
    assert(extra==up);
    for(int a=0;a<n;a++){
        assert((g.longer[a]&~next.longer[a])==down[a]);
        assert((next.longer[a]&~g.longer[a])==((g.derived[a]&i[a])|up[a]));
        EACH(c,down[a])assert(next.life[a][c]==4 && (next.derived[a]&bit(c)));
    }
}
struct Score {
    int n=0,h=0;
    Score(const Graph& g,B src,const R& i) {
        EACH(a,src){
            n+=__builtin_popcountll(g.g[a]);
            h+=__builtin_popcountll(g.g[a]&i[a]);
        }
    }
    double one() const {return n?double(h)/n:0;}
};
struct Pair {
    long budget=0;
    double eq=0,base=0;
    int w=0,t=0,l=0,ow=0,ot=0,ol=0;
    void add(Score self,Score ref){
        int m=min(self.n,ref.n);
        budget+=m;eq+=m*self.one();base+=m*ref.one();
    }
    void finish(double one,double other){
        auto sign=[](double d,int&win,int&tie,int&loss){
            if(d>1e-8)win++;else if(d< -1e-8)loss++;else tie++;
        };
        sign(eq-base,w,t,l);sign(one-other,ow,ot,ol);
    }
    void print(ostream& o) const {
        o<<','<<budget<<','<<eq<<','<<base<<','<<w<<','<<t<<','<<l
         <<','<<ow<<','<<ot<<','<<ol;
    }
};
struct Row {
    long cap=0,g=0,m=0,n=0,h=0;
    double peak=0,one=0;
    int sat=0,fullTicks=0,peakL=0,endL=0,gain=0,loss=0;
    int fromDirect=0,hadDirect=0,exposed=0,exposedDirect=0;
    int offered=0,included=0,on=0,up=0,down=0,extra=0,never=0,seenDrop=0;
    Pair p[2];
    void score(Score s,Score pin,Score ttl){
        n+=s.n;h+=s.h;one+=s.one();
        offered+=s.n>0;included+=s.h>0;
        p[0].add(s,pin);p[1].add(s,ttl);
    }
    void track(int count,const Graph& before,const Graph& after,const R& credit,const R& ever,R& direct,R& touched,const R& input){
        int ng=sizeR(after.g),nl=sizeR(after.longer);
        cap+=count;g+=ng;m+=nl;
        peak=max(peak,double(ng)/count);peakL=max(peakL,nl);
        fullTicks+=ng==count;
        if(input!=R{}){exposed+=sizeR(before.longer);exposedDirect+=sizeR(direct);}
        int lost=0;
        for(int i=0;i<40;i++){
            assert(!(after.g[i]&bit(i)) && !(after.longer[i]&~after.g[i]));
            assert(!(after.longer[i]&after.derived[i]));
            assert(!(credit[i]&~(before.derived[i]&after.longer[i])));
            gain+=__builtin_popcountll(after.longer[i]&~before.longer[i]);
            B drop=before.longer[i]&~after.longer[i];
            lost+=__builtin_popcountll(drop);
            fromDirect+=__builtin_popcountll(drop&direct[i]);
            hadDirect+=__builtin_popcountll(drop&touched[i]);
            direct[i]=(direct[i]|(input[i]&before.derived[i]))&after.longer[i];
            touched[i]=(touched[i]|input[i])&after.longer[i];
            never+=__builtin_popcountll(credit[i]&~ever[i]);
            seenDrop+=__builtin_popcountll(drop&ever[i]);
        }
        extra+=sizeR(credit);up+=credit!=R{};
        loss+=lost;down+=lost>0;
    }
    void finish(const Graph& state,const Row& pin,const Row& ttl){
        sat+=fullTicks>0;endL+=sizeR(state.longer);on+=extra>0;
        p[0].finish(one,pin.one);p[1].finish(one,ttl.one);
    }
    void merge(const Row& a){
        exposed+=a.exposed;exposedDirect+=a.exposedDirect;
        fromDirect+=a.fromDirect;hadDirect+=a.hadDirect;
        cap+=a.cap;g+=a.g;m+=a.m;n+=a.n;h+=a.h;one+=a.one;
        peak=max(peak,a.peak);peakL=max(peakL,a.peakL);
        sat+=a.sat;fullTicks+=a.fullTicks;endL+=a.endL;gain+=a.gain;loss+=a.loss;
        offered+=a.offered;included+=a.included;on+=a.on;up+=a.up;down+=a.down;
        extra+=a.extra;never+=a.never;seenDrop+=a.seenDrop;
        for(int j=0;j<2;j++){
            Pair& u=p[j];const Pair& v=a.p[j];
            u.budget+=v.budget;u.eq+=v.eq;u.base+=v.base;
            u.w+=v.w;u.t+=v.t;u.l+=v.l;u.ow+=v.ow;u.ot+=v.ot;u.ol+=v.ol;
        }
    }
    string prefix(int id,int lap,string arm) const {
        ostringstream o;
        o<<setprecision(12)<<id<<','<<lap<<','<<arm<<','<<cap<<','<<g<<','<<m<<','
         <<double(g)/cap<<','<<double(m)/cap<<','<<peak<<','<<sat<<','<<peakL<<','
         <<endL<<','<<gain<<','<<loss<<','<<n<<','<<h<<','<<double(h)/n<<','<<one;
        return o.str();
    }
};
}
int main(){
    ifstream prior("../049/chorale.csv");
    assert(prior);
    string line;
    set<string> archive;
    while(getline(prior,line)){
        size_t start=0;
        for(int k=0;k<18;k++)start=line.find(',',start)+1;
        archive.insert(line.substr(0,start-1));
    }
    ofstream out("chorale.csv"),by("chorale_songs.csv");
    out<<setprecision(12)<<"song,lap,arm,capacity,sumG,sumL,densityG,densityL,peakFraction,fullSongs,peakL,endL,gainL,lostL,n,h,precision,one,offered,included,fullTicks,onSongs,upTicks,downTicks,extra,extraNever,dropEver,fromDirect,hadDirect,exposed,exposedDirect";
    for(string base:{"pin","ttl128"})for(string name:{"budget","eq","ref","w","t","l","oneW","oneT","oneL"})out<<','<<base<<'_'<<name;
    out<<'\n';
    by<<setprecision(12)<<"song,lap,arm,G,L,extra,lostL,one,vsPin,vsTTL,eqDiffPin,eqDiffTTL\n";
    array<array<Row,K>,3> all{};
    int checked=0,songs=0,times=0,edges=0;
    auto emit=[&](int id,int lap,int j,const Row& row){
        string s=row.prefix(id,lap+1,arms[j]);
        if(j<4){assert(archive.count(s));checked++;}
        if(!id){
            out<<s<<','<<row.offered<<','<<row.included<<','<<row.fullTicks<<','<<row.on<<','
               <<row.up<<','<<row.down<<','<<row.extra<<','<<row.never<<','<<row.seenDrop<<','<<row.fromDirect<<','<<row.hadDirect<<','<<row.exposed<<','<<row.exposedDirect;
            for(const Pair& pair:row.p)pair.print(out);
            out<<'\n';
        }
    };
    int id,rate,n,T;
    while(cin>>id>>rate>>n>>T){
        string label;for(int i=0;i<n;i++)cin>>label;
        vector<R> tape(T);
        vector<B> src(T);
        R ever{};
        for(int t=0;t<T;t++){
            int k;cin>>k;
            while(k--){int e;cin>>e;tape[t][e/n]|=bit(e%n);ever[e/n]|=bit(e%n);}
            cin>>src[t];
        }
        if(!rate)continue;
        assert(rate==4);songs++;
        array<Graph,K> states{};array<R,K> direct{},touched{};
        for(int lap=0;lap<3;lap++){
            B prev=0;
            array<Row,K> rows{};
            for(int t=0;t<T;t++){
                const R& i=tape[t];
                if(i!=R{}){
                    if(!lap){times++;edges+=sizeR(i);}
                    Score pin(states[0],prev,i),ttl(states[1],prev,i);
                    for(int j=0;j<K;j++)rows[j].score(Score(states[j],prev,i),pin,ttl);
                }
                if(src[t])prev=src[t];
                for(int j=0;j<K;j++){
                    auto old=states[j];
                    R extra=step50(states[j],n,i,arms[j]);
                    if(j>=4) audit(old,states[j],i,extra,n,arms[j]);
                    rows[j].track(n*(n-1),old,states[j],extra,ever,direct[j],touched[j],i);
                    if(j>=4 && sizeR(states[j].g)==n*(n-1))
                        cerr<<"full "<<arms[j]<<" song "<<id<<" lap "<<lap+1<<" tick "<<(t+1)<<" n "<<n<<" L "<<sizeR(states[j].longer)<<'\n';
                }
            }
            for(int j=0;j<K;j++){
                auto &r=rows[j];
                r.finish(states[j],rows[0],rows[1]);
                emit(id,lap,j,r);
                if(j>=4)by<<id<<','<<lap+1<<','<<arms[j]<<','<<r.g<<','<<r.m<<','<<r.extra<<','
                    <<r.loss<<','<<r.one<<','<<r.one-rows[0].one<<','<<r.one-rows[1].one<<','
                    <<r.p[0].eq-r.p[0].base<<','<<r.p[1].eq-r.p[1].base<<'\n';
                all[lap][j].merge(r);
            }
        }
    }
    assert(songs==60 && times==4381 && edges==10990);
    for(int lap=0;lap<3;lap++)for(int j=0;j<K;j++)emit(0,lap,j,all[lap][j]);
    assert(checked==732);
    cerr<<"Verified "<<checked<<" archived rows through one.\n";
}
