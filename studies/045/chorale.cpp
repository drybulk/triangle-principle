#include <bits/stdc++.h>
#include "../044/engine.hpp"
using namespace std;
using E=tuple<int,int,int>; // state D/O/L = 0/1/2, prior frequency, observed now
int state(const Graph& x,int a,int b){
    return (x.derived[a]&bit(b))?0:((x.longer[a]&bit(b))?2:1);
}
const string labels[]={"D","O","L","OL","G","L>OD","L>O>D","O>L>D","online"};
struct Score{
    long long N=0,H=0,available=0,budget=0;
    double flat=0,one=0,oneFreq=0,withFallback=0,top4=0,flat4=0;
    void add(int j,const vector<E>& pool,double fallback){
        map<int,array<int,2>,greater<int>> bins;
        int n=0,h=0,count=0,hits=0;pair<int,int> best{-1,0};
        for(auto [s,f,y]:pool){
            if((j<3&&s!=j)||(j==3&&!s))continue;
            int rank=j==5?(s==2):j==6?s:j==7?(s==1?2:s==2):0;
            n++;h+=y;bins[rank][0]++;bins[rank][1]+=y;
            auto z=make_pair(rank,f);
            if(z>best)best=z,count=hits=0;
            if(z==best)count++,hits+=y;
        }
        if(!n){withFallback+=fallback;return;}
        available++;N+=n;H+=h;
        flat+=1.*h/n;
        auto v=bins.begin()->second;
        one+=1.*v[1]/v[0];oneFreq+=1.*hits/count;
        withFallback+=1.*hits/count;
        int left=min(n,4);budget+=left;flat4+=1.*left*h/n;
        for(auto [z,q]:bins){
            int m=min(left,q[0]);top4+=1.*m*q[1]/q[0];left-=m;
        }
    }
};
struct Counts{
    Score score[9];
    long long decay=0,regrow=0,last=0,mask[16]{},paths[4]{},single[4]{};
    void record(int n,B src,const R& I,const Graph&x,int freq[][40]){
        vector<E> past,g;
        EACH(a,src)for(int b=0;b<n;b++){
            int f=freq[a][b],y=!!(I[a]&bit(b));
            if(f)past.emplace_back(0,f,y);
            if(x.g[a]&bit(b))g.emplace_back(state(x,a,b),f,y);
        }
        Score temp;temp.add(8,past,0);
        for(int j=0;j<=8;j++)score[j].add(j,j==8?past:g,temp.oneFreq);
    }
    void origin(const Graph& x,int a,int c){
        int maskval=0,m=0;
        EACH(b,x.g[a]){
            if(!(x.g[b]&bit(c))||bool(x.f[a]&bit(b))==bool(x.f[b]&bit(c)))continue;
            int i=state(x,a,b),j=state(x,b,c),r=i*j?i+j-2:3;
            paths[r]++;maskval|=1<<r;m++;
        }
        assert(m);regrow++;mask[maskval]++;
        if(m==1)single[__builtin_ctz(maskval)]++;
    }
};
int main(){
    ofstream out("chorale.csv"),why("chorale_origin.csv");
    out<<setprecision(14)<<"song,group,n,h,precision,available,flat1,state1,freq1,freqFallback,budget4,flat4,state4\n";
    why<<"song,decay,lastTickDecay,regrow,pathsOO,pathsOL,pathsLL,pathsD,soleOO,soleOL,soleLL,soleD";
    for(int j=1;j<=15;j++)why<<",mask"<<j;
    why<<'\n';
    Counts all;
    int id,rate,n,T,num=0,ticks=0;
    while(cin>>id>>rate>>n>>T){
        string s;for(int i=0;i<n;i++)cin>>s;
        Law l{n,8,4,true,World};Graph x;R expired{};B src=0;
        int freq[40][40]{};Counts song;
        for(int t=1;t<=T;t++){
            int m;cin>>m;R I{};while(m--){int e;cin>>e;I[e/n]|=bit(e%n);}
            B now;cin>>now;if(!rate)continue;
            if(I!=R{}){
                ticks++;
                for(auto q:{&song,&all})q->record(n,src,I,x,freq);
            }
            if(now)src=now;
            auto p=x.infer(l);auto y=x;y.write(l,p,I);
            for(int a=0;a<n;a++){
                EACH(c,I[a])freq[a][c]++;
                EACH(c,expired[a]&p[a]&~I[a]){
                    assert(!(x.g[a]&bit(c))&&(y.derived[a]&bit(c)));
                    for(auto q:{&song,&all})q->origin(x,a,c);
                }
                expired[a]=x.derived[a]&~y.g[a];
                for(auto q:{&song,&all}){
                    int k=__builtin_popcountll(expired[a]);q->decay+=k;
                    if(t==T)q->last+=k;
                }
            }
            x=y;
        }
        if(!rate)continue;
        num++;
        auto print=[&](int id,const Counts&q){
            for(int j=0;j<=8;j++){
                auto v=q.score[j];
                out<<id<<','<<labels[j]<<','<<v.N<<','<<v.H<<',';
                if(v.N)out<<1.*v.H/v.N;
                out<<','<<v.available<<','<<v.flat<<','<<v.one<<','<<v.oneFreq<<','<<v.withFallback<<','<<v.budget<<','<<v.flat4<<','<<v.top4<<'\n';
            }
            why<<id<<','<<q.decay<<','<<q.last<<','<<q.regrow;
            for(auto v:q.paths)why<<','<<v;
            for(auto v:q.single)why<<','<<v;
            for(int j=1;j<=15;j++)why<<','<<q.mask[j];
            why<<'\n';
        };
        print(id,song);
        if(num==60)print(0,all);
    }
    assert(num==60&&ticks==4381&&all.decay==551884&&all.regrow==289629);
    auto q=all.score;
    assert(q[4].N==155107&&q[4].H==4963&&abs(q[4].withFallback-837.05)<.005&&abs(q[8].oneFreq-872.47)<.005);
    assert(q[4].N==q[0].N+q[1].N+q[2].N&&q[4].H==q[0].H+q[1].H+q[2].H);
}
