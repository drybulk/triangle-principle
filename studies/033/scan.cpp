#include <bits/stdc++.h>
using namespace std;
using B=uint64_t;
using Row=array<B,40>;
int N,mode;
B bit(int i){return 1ULL<<i;}
int pop(B x){return __builtin_popcountll(x);}
int lo(B x){return __builtin_ctzll(x);}
int sizeOf(const Row& a){int n=0;for(int i=0;i<N;i++)n+=pop(a[i]);return n;}
struct State{Row g{},f{},age[8]{};};
struct Info{Row used{},via{},other{};};
B paths(const State&s,int i,int j){
    if(!(s.g[i]&bit(j)))return 0;
    return ((s.f[i]&bit(j))?(s.g[j]^s.f[j]):s.f[j])&~bit(i);
}
void step(State &s,const Row& obs,int t,Info& h){
    for(int i=0;i<N;i++)for(B b=s.g[i];b;b&=b-1){
        int j=lo(b);B z=paths(s,i,j);
        if(!z)continue;
        h.used[i]|=bit(j);h.used[j]|=z;
        (j?h.other:h.via)[i]|=z;
    }
    for(int i=0;i<N;i++){
        B p=h.via[i]|h.other[i],u=h.used[i];
        B v=mode==0?p|obs[i]:mode==1?(p&~u)|obs[i]:(p|obs[i])&~u;
        s.age[t%8][i]=s.f[i]=v;
        B a=0;for(auto& r:s.age)a|=r[i];
        s.g[i]=a;
    }
}
int main(){
    ofstream runs("runs.csv"),ev("events.csv");
    runs<<"song,anchor,mode,start,end,wake,freshWake,everWake,maxGap,scoreG,scoreF,lost,tailWake,stop,out,act,tail128new,tail128outNew,tail128used,tail128via,tail128active,unusedScore,noIn,scoreIn,tailIn,tailReadTicks,tailOutBirthTicks\n";
    ev<<"song,anchor,mode,t,event,c,x,u,fresh\n";
    int id,k,start,end;string n[40];
    while(cin>>id>>N>>k>>start>>end){
        assert(N<=40);
        for(int i=0;i<N;i++)cin>>n[i];
        vector<Row> seq(end+1);
        for(int t=1;t<=end;t++){
            int l;cin>>l;while(l--){int a,b;cin>>a>>b;seq[t][a]|=bit(b);}
        }
        seq[start][0]=bit(k);seq[start][k]|=1;
        for(mode=0;mode<3;mode++){
            string key=to_string(id)+","+n[k]+","+to_string(mode)+",";
            State s; B ever=0; int ni=0,si=0,inc=0,rt=0,bt=0;
            int wake=0,fresh=0,first=0,gap=0,mx=0,sg=0,sf=0,lost=0,tw=0,last=0,birth=0,ob=0,read=0,via=0,active=0,unused=0;
            for(int t=start;t<=end+10000;t++){
                State old=s;Info h;
                const Row empty{};
                const Row& obs=t<=end?seq[t]:empty;
                step(s,obs,t,h);last=t;
                inc=0;
                for(int i=1;i<N;i++)inc+=s.g[i]&1;
                if(!inc&&!ni)ni=t;
                assert(!ni||!inc);
                if(t==end)si=inc;
                B a=old.g[0],b=s.g[0],f=s.f[0];
                if(t>start)assert(!(b&&!a));
                bool restart=t>start&&!old.f[0]&&f;
                if(restart){
                    if(t<=end){wake++;fresh+=bool(f&~a);first+=bool(f&~ever);mx=max(mx,gap);}
                    else tw++;
                }
                gap=f?0:gap+1;
                if(t<=end){
                    unused+=pop(old.f[0]&~h.used[0]);
                    for(B z=a&~b;z;z&=z-1)ev<<key<<t<<",loss,"<<n[lo(z)]<<",,,0\n";
                    for(B z=b&~a;z;z&=z-1){
                        int c=lo(z),j=0;
                        for(B r=a;r;r&=r-1)if(paths(old,0,lo(r))&bit(c)){j=lo(r);break;}
                        assert(j||t==start);
                        ev<<key<<t<<","<<(restart?"wake":"birth")<<","<<n[c]<<","<<n[j]<<",,"<<!(ever&bit(c))<<"\n";
                    }
                    // Sole path through m, effective write, next all-note W lost under deletion.
                    for(int x=1;x<N;x++)for(B z=h.via[x]&~h.other[x]&s.f[x]&~obs[x];z;z&=z-1){
                        int c=lo(z);B q=paths(s,x,c)&~1ULL;
                        if(!q)continue;
                        State cut=old;
                        cut.g[0]&=~bit(c);cut.f[0]&=~bit(c);
                        for(auto &r:cut.age)r[0]&=~bit(c);
                        Info ctrl;step(cut,obs,t,ctrl);
                        assert(!(cut.f[x]&bit(c)));
                        q&=~paths(cut,x,c);
                        if(!q)continue;
                        if(sizeOf(s.g)==sizeOf(cut.g)&&sizeOf(s.f)==sizeOf(cut.f))continue;
                        ev<<key<<t<<",role,"<<n[c]<<","<<n[x]<<","<<n[lo(q)]<<","<<!(old.g[x]&bit(c))<<"\n";
                    }
                    if(t==end){sg=pop(b);sf=pop(f);}
                }
                ever|=b;
                if(!b&&!lost)lost=t;
                if(t>end+10000-128){
                    for(int i=1;i<N;i++){birth+=pop(s.f[i]&~old.g[i]&~1ULL);via+=pop(h.via[i]);}
                    rt+=bool(h.used[0]);bt+=bool(b&~a);ob+=pop(b&~a);read+=pop(h.used[0]);active+=pop(f);
                }
                if(t>=end&&!b)break;
            }
            runs<<key<<start<<','<<end<<','<<wake<<','<<fresh<<','<<first<<','<<mx<<','<<sg<<','<<sf<<','<<lost<<','<<tw<<','<<last<<','<<pop(s.g[0])<<','<<pop(s.f[0])<<','<<birth<<','<<ob<<','<<read<<','<<via<<','<<active<<','<<unused<<','<<ni<<','<<si<<','<<inc<<','<<rt<<','<<bt<<'\n';
            runs.flush();
        }
    }
}
