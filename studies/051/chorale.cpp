#include <bits/stdc++.h>
#include "policy.hpp"
using namespace std;

namespace {
constexpr int K=22;
const array<string,K> arms={"pin","ttl128","hit","sole","cue","miss","absent",
    "cueI","missUp","missDown","missI","absentUp","absentDown","absentI",
    "miss+","missUp+","missDown+","missI+","absent+","absentUp+","absentDown+","absentI+"};
int sizeR(const R& r) {
    int z=0;
    for(B b:r) z+=__builtin_popcountll(b);
    return z;
}
// Compare credit and demotion to an independent enumeration. The + masks exist in the evaluator only.
struct Check {
    int noUp=0,noDown=0,newDown=0,shield=0;
    void check(const State& st,const Graph& next,const R& i,const Delta50& d,int n,
               const string& arm,const R *protectedMask){
        const Graph& g=st.g;
        bool miss=arm.find("miss")==0, absent=arm.find("absent")==0;
        bool extUp=arm.back()=='I'||arm.find("Up")!=string::npos;
        bool extDown=arm.back()=='I'||arm.find("Down")!=string::npos;
        R up{},down{},oldUp{},oldDown{};
        for(int a=0;a<n;a++)if(i[a]){
            for(int c=0;c<n;c++)if(a!=c){
                int unique=-1,paths=0;
                for(int b=0;b<n;b++){
                    if(!(g.g[a]&bit(b))||!(g.g[b]&bit(c)))continue;
                    bool f=g.f[a]&bit(b),s=g.f[b]&bit(c),trigger=extDown?bool(st.ext[a]&bit(b)):f;
                    if(f!=s){paths++;unique=b;}
                    if(!(g.longer[b]&bit(c)) || (i[b]&bit(c)))continue;
                    if(miss&&!s&&!(i[a]&bit(c))){
                        if(f)oldDown[b]|=bit(c);
                        if(trigger)down[b]|=bit(c);
                    }
                    if(absent&&(i[a]&bit(c))){
                        if(!f)oldDown[b]|=bit(c);
                        if(!trigger)down[b]|=bit(c);
                    }
                }
                if(paths==1 && (i[a]&bit(c)) && (g.f[a]&bit(unique)) &&
                    (g.derived[unique]&bit(c)) && !(i[unique]&bit(c))){
                    oldUp[unique]|=bit(c);
                    if(!extUp||(st.ext[a]&bit(unique)))up[unique]|=bit(c);
                }
            }
        }
        assert(d.promote==up);
        for(int a=0;a<n;a++){
            noUp+=__builtin_popcountll(oldUp[a]&~up[a]);
            noDown+=__builtin_popcountll(oldDown[a]&~down[a]);
            newDown+=__builtin_popcountll(down[a]&~oldDown[a]);
            if(protectedMask){
                shield+=__builtin_popcountll(down[a]&protectedMask->at(a));
                down[a]&=~protectedMask->at(a);
            }
            assert((g.longer[a]&~next.longer[a])==down[a]);
            assert((next.longer[a]&~g.longer[a])==((g.derived[a]&i[a])|up[a]));
            EACH(c,down[a])assert(next.life[a][c]==4 && (next.derived[a]&bit(c)));
        }
        assert(d.demote==down);
    }
};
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
struct Row : Check {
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
        noUp+=a.noUp;noDown+=a.noDown;newDown+=a.newDown;shield+=a.shield;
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
int main(int argc,char** argv){
    bool scoreRows=argc==2 && string(argv[1])=="rows";
    assert(argc==1||scoreRows);
    ifstream prior("../050/chorale.csv");
    assert(prior);
    string line;
    set<string> archive;
    while(getline(prior,line)){
        archive.insert(line);
    }
    ofstream out(scoreRows?"chorale_clock.csv":"chorale.csv"),by;
    if(!scoreRows)by.open("chorale_songs.csv");
    out<<setprecision(12)<<"song,lap,arm,capacity,sumG,sumL,densityG,densityL,peakFraction,fullSongs,peakL,endL,gainL,lostL,n,h,precision,one,offered,included,fullTicks,onSongs,upTicks,downTicks,extra,extraNever,dropEver,fromDirect,hadDirect,exposed,exposedDirect";
    for(string base:{"pin","ttl128"})for(string name:{"budget","eq","ref","w","t","l","oneW","oneT","oneL"})out<<','<<base<<'_'<<name;
    out<<",noUp,noDown,newDown,shield\n";
    if(!scoreRows)by<<setprecision(12)<<"song,lap,arm,G,L,extra,lostL,one,vsPin,vsTTL,eqDiffPin,eqDiffTTL\n";
    array<array<Row,K>,3> all{};
    int checked=0,songs=0,times=0,edges=0;
    auto emit=[&](int id,int lap,int j,const Row& row){
        string s=row.prefix(id,lap+1,arms[j]);

        if(!id){
            ostringstream prev; prev<<setprecision(12)<<s<<','<<row.offered<<','<<row.included<<','<<row.fullTicks<<','<<row.on<<','
               <<row.up<<','<<row.down<<','<<row.extra<<','<<row.never<<','<<row.seenDrop<<','<<row.fromDirect<<','<<row.hadDirect<<','<<row.exposed<<','<<row.exposedDirect;
            for(const Pair& pair:row.p)pair.print(prev);
            if(!scoreRows&&j<7){assert(archive.count(prev.str()));checked++;}
            out<<prev.str();
            out<<","<<row.noUp<<","<<row.noDown<<","<<row.newDown<<","<<row.shield<<"\n";
        }
    };
    long adjacent=0,shared=0,eligible=0;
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
        if(rate!=(scoreRows?0:4))continue;
        songs++;
        array<State,K> states{};array<R,K> direct{},touched{};
        for(int lap=0;lap<3;lap++){
            B prev=0;
            array<Row,K> rows{};
            for(int t=0;t<T;t++){
                const R& i=tape[t];
                if(i!=R{}){
                    if(!lap){times++;edges+=sizeR(i);}
                    const R& last=states[0].ext;
                    adjacent+=last!=R{};
                    for(int a=0;a<n;a++)if(last[a]&&i[a]){
                        ++shared;
                        EACH(b,last[a])eligible+=__builtin_popcountll(i[a]&~bit(b));
                    }
                    Score pin(states[0].g,prev,i),ttl(states[1].g,prev,i);
                    for(int j=0;j<K;j++)rows[j].score(Score(states[j].g,prev,i),pin,ttl);
                }
                if(src[t])prev=src[t];
                for(int j=0;j<K;j++){
                    auto old=states[j];
                    const string& name=arms[j];
                    bool protect=name.back()=='+';
                    string arm=protect?name.substr(0,name.size()-1):name;
                    const R *shield=protect?&direct[j]:nullptr;
                    auto d=step51(states[j],n,i,arm,shield);
                    assert(states[j].ext==i);
                    auto& g=states[j].g;
                    // Full-state equality is stronger than a tie in the score.
                    if(!scoreRows && (arm=="cueI"||arm=="missI")){
                        const Graph &p=states[0].g;
                        assert(g.g==p.g&&g.f==p.f&&g.longer==p.longer&&g.derived==p.derived);
                        assert(!memcmp(g.life,p.life,sizeof g.life));
                    }
                    if(j>=4)rows[j].check(old,g,i,d,n,arm,shield);
                    rows[j].track(n*(n-1),old.g,g,d.promote,ever,direct[j],touched[j],i);
                    if(j>=4 && sizeR(g.g)==n*(n-1))
                        cerr<<"full "<<arms[j]<<" song "<<id<<" lap "<<lap+1<<" tick "<<(t+1)<<" n "<<n<<" L "<<sizeR(g.longer)<<'\n';
                }
            }
            for(int j=0;j<K;j++){
                auto &r=rows[j];
                r.finish(states[j].g,rows[0],rows[1]);
                emit(id,lap,j,r);
                if(!scoreRows&&j>=4&&lap==2)by<<id<<','<<lap+1<<','<<arms[j]<<','<<r.g<<','<<r.m<<','<<r.extra<<','
                    <<r.loss<<','<<r.one<<','<<r.one-rows[0].one<<','<<r.one-rows[1].one<<','
                    <<r.p[0].eq-r.p[0].base<<','<<r.p[1].eq-r.p[1].base<<'\n';
                all[lap][j].merge(r);
            }
        }
    }
    assert(songs==60 && times==4381 && edges==10990);
    for(int lap=0;lap<3;lap++)for(int j=0;j<K;j++)emit(0,lap,j,all[lap][j]);
    cerr<<"both ticks observed: "<<adjacent<<", common sources: "<<shared<<", distinct endpoints: "<<eligible<<'\n';
    if(scoreRows)return 0;
    assert(checked==21);
    cerr<<"Verified "<<checked<<" archived aggregate rows.\n";
}
