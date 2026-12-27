#include <bits/stdc++.h>
#include "../policy.hpp"
using namespace std;
constexpr int N=29;
constexpr B sense=(B(1)<<N)-8, audio=sense&~((B(1)<<12)-1);
int countB(B b){return __builtin_popcountll(b);}
struct Clip{array<R,10> tick{};B vel=0,snd=0;};
Clip clips[32][4];
void load(){
    ifstream f("../../048/field/readings.csv");string line;getline(f,line);
    int rows=0;
    while(getline(f,line)){
        int seed,m,h,t;double speed;int sound;int v[9],z[9];
        for(int j=0;j<9;j++){
            if(j){getline(f,line);assert(f);}
            replace(line.begin(),line.end(),',',' ');
            istringstream s(line);s>>seed>>m>>h>>t>>speed>>sound>>v[j]>>z[j];
            assert(s&&t==j);
        }
        int u=m<0?1:2;
        auto &a=clips[seed][2*(u-1)+(h==42)];
        a.tick[0][0]=bit(u);a.tick[1][u]=1;
        for(int j=1;j<=8;j++){
            B V=v[j]!=v[j-1]?bit(3+v[j]):0,H=z[j]!=z[j-1]?bit(12+z[j]):0;
            if(j==1)a.vel=V,a.snd=H;
            a.tick[j][0]=V|H;
            EACH(b,V|H)a.tick[j+1][b]=1;
        }
        assert(a.vel);rows++;
    }
    assert(rows==128);
    for(auto& c:clips){
        assert(c[1].snd==c[3].snd&&c[0].snd==c[2].snd);
        assert(c[0].vel==c[1].vel&&c[2].vel==c[3].vel&&c[0].vel!=c[2].vel);
    }
}
struct Metric{
    int n=0,v=0,h=0,aud=0,opp=0,exact=0,pair=0,total=0,both=0;
    void add(B z,B vel,B snd,B other){
        n++;v+=!!(z&vel);h+=!!(z&snd);aud+=!!(z&audio);opp+=!!(z&other);
        exact+=z==vel;total+=countB(z);both+=!!(z&vel)&&!!(z&snd);
    }
};
struct Tally{
    int runs=0,credit=0,activations=0;
    int role[4][3]{};
    Metric m[2][5];
    void update(const Graph&g,const R&i,const R&c,Clip* cl,bool sole){
        for(int j=0;j<N;j++)credit+=countB(c[j]);
        if(!(c[1]|c[2]))return;
        R multi{};if(sole)g.infer({N,8,4,true,World},nullptr,&multi);
        for(int u:{1,2})EACH(z,c[u]&sense){
            int type=!!(i[u]&1)+2*!!(i[0]&bit(z));
            assert(type);
            auto ok=[&](int a,int b,int d){
                return !(multi[a]&bit(d))&&bool(g.g[a]&bit(b))&&bool(g.g[b]&bit(d))
                    && (bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(d)));
            };
            if((type&1)&&!ok(u,z,0))type-=1;
            if((type&2)&&!ok(0,u,z))type-=2;
            assert(type);
            int k=bit(z)==cl[2*(u-1)].vel?0:bit(z)&audio?1:bit(z)==cl[2*(2-u)].vel?2:3;
            role[k][type-1]++;
        }
    }
};
void sample(Tally& t,Graph&g,int w,string arm,Clip* c,int which){
    array<B,4> p[2];
    for(int j:{0,1}){
        int u=j+1;Graph h=g;R in{};in[0]=bit(u);step49(h,N,in,arm);
        B output=h.infer({N,8,4,true,World})[0];
        p[j]={g.longer[u]&sense,g.g[u]&sense,h.g[u]&~h.f[u]&sense,output&sense};
    }
    for(int r=0;r<5;r++){
        bool both=true;
        for(int j:{0,1}){
            if(which>=0&&j!=which/2)continue;
            B value=r==4?p[j][3]&~p[1-j][3]:p[j][r];
            B vel=c[2*j].vel;
            t.m[w][r].add(value,vel,c[which<0?2*j+1:which].snd,c[2-2*j].vel);
            both&=value==vel;
        }
        if(which<0)t.m[w][r].pair+=both;
    }
}
void trial(Tally &t,string arm,Clip*c,const vector<int>&seq,int period,int which){
    Graph g;int start=t.credit;
    for(int j=0;j<int(seq.size());j++){
        if(j)for(int k=10;k<period;k++)step49(g,N,{},arm);
        for(const R&i:c[seq[j]].tick){
            assert(!(i[1]&sense)&&!(i[2]&sense));
            Graph old=g;R credit=step49(g,N,i,arm);
            t.update(old,i,credit,c,arm=="sole");
        }
    }
    t.runs++;t.activations+=t.credit>start;
    for(int j=1;j<=128;j++){
        step49(g,N,{},arm);
        if(j==16||j==128)sample(t,g,j==128,arm,c,which);
    }
}
int main(){
    load();
    ofstream out("score.csv"),cr("credit.csv");
    out<<"arm,kind,interval,laps,wait,readout,n,velocity,heard,anyAudio,opposite,exact,pairs,nCandidates,vAndH\n";
    cr<<"arm,kind,interval,laps,runs,active,total";
    for(string k:{"v","audio","opposite","other"})for(string j:{"First","Second","Both"})cr<<','<<k<<j;
    cr<<'\n';
    for(string arm:{"world","pin","active","ttl128","hit","sole"})
    for(string kind:{"all","simul","repeat","cross","muted","shuffle"})
    for(int period:{10,11,14,26})for(int laps:{1,4}){
        bool single=kind=="all"||kind=="simul";
        if(single&&(period!=10||laps!=1))continue;
        if(kind=="repeat"&&laps!=4)continue;
        if((kind=="shuffle"||kind=="muted")&&(laps!=4||period!=10))continue;
        Tally t{};
        for(auto &source:clips){
            if(kind!="all"&&!source[1].snd)continue;
            Clip c[4];copy(begin(source),end(source),c);
            if(kind=="muted")for(auto &v:c)for(auto&i:v.tick){i[0]&=~audio;for(int k=12;k<N;k++)i[k]=0;}
            // Motor-only reversal while scoring the original action map.
            if(kind=="shuffle")for(int k=0;k<4;k++){
                c[k].tick[0][0]=bit(2-k/2);c[k].tick[1][1]=c[k].tick[1][2]=0;c[k].tick[1][2-k/2]=1;
            }
            if(single||kind=="repeat"){
                for(int j=0;j<4;j++)if(j%2||kind=="all")
                    trial(t,arm,c,vector<int>(laps,j),period,j);
            }else{
                array<int,4> ord={0,1,2,3};
                do{
                    vector<int> seq;
                    for(int k=0;k<laps;k++)seq.insert(seq.end(),ord.begin(),ord.end());
                    trial(t,arm,c,seq,period,-1);
                }while(next_permutation(ord.begin(),ord.end()));
            }
        }
        string tag=arm+","+kind+","+to_string(period)+","+to_string(laps);
        cr<<tag<<','<<t.runs<<','<<t.activations<<','<<t.credit;
        for(auto &k:t.role)for(auto j:k)cr<<','<<j;
        cr<<'\n';
        for(int w:{0,1}){
            int j=0;
            for(string r:{"L","G","W","P","diff"}){
                auto a=t.m[w][j++];out<<tag<<','<<(w?128:16)<<','<<r;
                for(int v:{a.n,a.v,a.h,a.aud,a.opp,a.exact,a.pair,a.total,a.both})out<<','<<v;
                out<<'\n';
            }
        }
    }
}
