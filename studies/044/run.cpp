#include <bits/stdc++.h>
#include "engine.hpp"
using namespace std;
int id,n,T;vector<R>I;vector<B>L;string sy[40];
int countB(B b){return __builtin_popcountll(b);}
int sizeR(const R&r){int z=0;for(B v:r)z+=countB(v);return z;}
struct Pick{
    int N=0,H=0,top=-1,m=0,y=0;
    void add(int f,bool hit){
        N++;H+=hit;
        if(f>top)top=f,m=y=0;
        if(f==top)m++,y+=hit;
    }
    double one()const{return m?double(y)/m:0;}
    double eq(int b)const{return N?double(b)*H/N:0;}
};
struct Tick{Pick G,F,Rd,U,D,Bas;double match=0,ctrl=0;int matched=0;};
#include "strata.hpp"
ofstream strata("strata.csv");
struct Trace{
    R read{},sole{};
    int born[40][40]{},freq[40][40]{};
    void observe(const Graph&x,const R&u,const R&m,const R&i,const R&p,const Graph&y,Law l,int t){
        for(int a=0;a<n;a++){
            read[a]|=u[a];
            B fresh=p[a]&~(x.g[a]|m[a]|i[a]);
            if(fresh)EACH(b,l.xorMode?x.g[a]:x.f[a]){
                B z=fresh&(l.xorMode?((x.f[a]&bit(b))?x.g[b]^x.f[b]:x.f[b]):x.g[b]);
                if(z)sole[a]|=bit(b),sole[b]|=z;
            }
        }
        for(int a=0;a<n;a++){
            read[a]&=y.g[a];sole[a]&=y.g[a];
            EACH(b,i[a])freq[a][b]++;
            EACH(b,y.g[a]&~x.g[a])born[a][b]=t;
        }
    }
    void auditA(const Graph&x,int t,Total (&tot)[3][5])const{
        EACH(a,L[t-1]){
            map<tuple<int,int,int>,array<Stratum,3>> cells[5];
            EACH(b,x.g[a]){
                int f=freq[a][b],time=born[a][b],life=x.life[a][b];
                bool v[3]={bool(read[a]&bit(b)),bool(sole[a]&bit(b)),bool(sole[a]&bit(b))};
                for(int i=0;i<5;i++){
                    if(i==4&&f>0)continue;
                    auto &r=cells[i][{i>=2?time:0,i>=3?life:0,i>=1?f:0}];
                    for(int j=0;j<3;j++)if(j!=2||(read[a]&bit(b)))r[j].add(v[j],I[t][a]&bit(b));
                }
            }
            for(int i=0;i<5;i++)for(auto &q:cells[i])for(int j=0;j<3;j++)tot[j][i].add(q.second[j]);
        }
    }
    Tick score(const Graph&x,int t,bool fixed)const{
        Tick q;
        EACH(a,L[t-1]){
            map<tuple<int,int,int>,array<int,4>> cells;
            for(int b=0;b<n;b++){
                B e=bit(b);bool hit=I[t][a]&e;int v=freq[a][b];
                if(v)q.Bas.add(v,hit);
                if(!(x.g[a]&e))continue;
                q.G.add(v,hit);
                if(x.f[a]&e)q.F.add(v,hit);
                if(read[a]&e)q.Rd.add(v,hit);
                if(sole[a]&e)q.U.add(v,hit);
                if(x.derived[a]&e)q.D.add(v,hit);
                if(fixed){
                    auto &r=cells[{born[a][b],x.life[a][b],v}];
                    int j=(read[a]&e)?0:2;
                    r[j]++;r[j+1]+=hit;
                }
            }
            for(auto &it:cells){
                auto v=it.second;int b=min(v[0],v[2]);if(!b)continue;
                q.matched+=b;q.match+=double(b)*v[1]/v[0];q.ctrl+=double(b)*v[3]/v[2];
            }
        }
        return q;
    }
};
ofstream scoreout("ticks.csv"),stats("structure.csv"),causal("causal.csv");
void audit(const vector<Graph>&pre,Law l,int t,int a,int b,const string&name){
    double eq=0,ceq=0; int count=0;
    int birth=t-1;
    while(birth>=1 && (pre[birth].g[a]&bit(b)))birth--;
    assert(birth>=1 && t-birth<=l.s);
    Graph prior=pre[birth];
    auto pp=prior.infer(l);pp[a]&=~bit(b);prior.write(l,pp,I[birth]);
    for(int j=birth+1;j<=t;j++)prior.write(l,prior.infer(l),I[j]);
    bool replaced=prior.longer[a]&bit(b);
    int joint=0, oldhit=0;
    Graph cut=pre[t];int first=0,impact=0,exposed=0,used=0,novel=0,follow=0,plus=0,minus=0,stay=0,unique=0,span=0;
    string example="-";
    for(int j=t;j<=min(T,t+32);j++){
        const Graph& x=pre[j];
        if(j>t&&(I[j][a]&bit(b)))break;
        R u{},m{};R p=x.infer(l,&u,&m);R v=cut.infer(l);
        if(j>t+8){
            span++;
            bool diff=!(cut.g[a]&bit(b));stay+=bool(x.g[a]&bit(b));exposed+=diff;
            if(x.g!=cut.g)impact++;
            if(diff&&(u[a]&bit(b))){
                used++;
                // Require the lost triangle to use this very edge and have no alternative proof.
                auto test=[&](int r,int s,int d){
                    if(r==d||!(x.g[r]&bit(s))||!(x.g[s]&bit(d)))return;
                    bool f=x.f[r]&bit(s),h=x.f[s]&bit(d);
                    if(!(l.xorMode?f!=h:f))return;
                    B e=bit(d);
                    if((x.g[r]|m[r]|I[j][r])&e)return;
                    unique++;
                    if(!((v[r]|cut.g[r])&e)){
                        novel++;
                        if(!((prior.g[r]|prior.infer(l)[r])&e))joint++;
                        if(!first)first=j,example=sy[r]+">"+sy[s]+">"+sy[d];
                    }
                };
                for(int z=0;z<n;z++)test(a,b,z),test(z,a,b);
            }
            if(I[j]!=R{}){
                follow++;
                int N=0,M=0,H=0,J=0;
                EACH(y,L[j-1]){
                    N+=countB(x.g[y]);M+=countB(cut.g[y]);
                    H+=countB(x.g[y]&I[j][y]);J+=countB(cut.g[y]&I[j][y]);
                }
                if(N&&M){
                    eq+=double(min(N,M))*H/N;ceq+=double(min(N,M))*J/M;count++;
                }
                EACH(r,L[j-1]){
                    oldhit+=countB(I[j][r]&x.g[r]&~cut.g[r]&~prior.g[r]);
                    plus+=countB(I[j][r]&x.g[r]&~cut.g[r]);
                    minus+=countB(I[j][r]&cut.g[r]&~x.g[r]);
                }
            }
        }
        if(j>t)prior.write(l,prior.infer(l),I[j]);
        cut.write(l,v,I[j],j==t?40*a+b:-1);
    }
    causal<<id<<','<<l.xorMode<<','<<l.k<<','<<name<<','<<t<<','<<sy[a]<<','<<sy[b]<<','<<span<<','<<stay<<','<<exposed<<','<<impact<<','<<used<<','<<unique<<','<<novel<<','<<first<<','<<example<<','<<follow<<','<<plus<<','<<minus<<','<<count<<','<<setprecision(12)<<eq<<','<<ceq<<','<<birth<<','<<replaced<<','<<joint<<','<<oldhit<<'\n';
}
void run(Law l,string name){
    vector<Graph> pre(T+2);
    Total tot[3][5]{};Trace z;int birth=0,decay=0,regrow=0,pr=0,peak=0,maxG=0;long long sum=0,con=0;R expired{};
    vector<array<int,3>> tests;
    for(int t=1;t<=T;t++){
        const auto &x=pre[t];
        if(I[t]!=R{}){
            if(l.mode==Fixed)z.auditA(x,t,tot);
            auto q=z.score(x,t,l.mode==Fixed);
            scoreout<<id<<','<<l.xorMode<<','<<l.k<<','<<name<<','<<t<<','<<sizeR(I[t]);
            for(auto a:{q.G,q.F,q.Rd,q.U,q.D,q.Bas})scoreout<<','<<a.N<<','<<a.H<<','<<a.one();
            scoreout<<','<<q.matched<<','<<q.match<<','<<q.ctrl<<'\n';
        }
        R u{},m{};R p=x.infer(l,&u,&m);auto &y=pre[t+1];y=x;
        R promote=y.write(l,p,I[t]);
        z.observe(x,u,m,I[t],p,y,l,t);
        for(int a=0;a<n;a++){
            B fresh=p[a]&~(x.g[a]|I[t][a]);
            birth+=countB(fresh);regrow+=countB(fresh&expired[a]);
            expired[a]=x.derived[a]&~y.g[a];decay+=countB(expired[a]);
            EACH(b,promote[a])tests.push_back({t,a,int(b)});
        }
        pr+=sizeR(promote);sum+=sizeR(y.g);con+=sizeR(y.longer);
        peak=max(peak,sizeR(y.longer));maxG=max(maxG,sizeR(y.g));
    }
    if(l.mode==Fixed)for(int j=0;j<3;j++)for(int i=0;i<5;i++){
        auto v=tot[j][i];
        strata<<setprecision(12)<<id<<','<<l.xorMode<<','<<l.k<<','<<j<<','<<i<<','<<v.n<<','<<v.A<<','<<v.B<<'\n';
    }
    if(l.mode==World)for(auto r:tests)audit(pre,l,r[0],r[1],r[2],name);
    Graph h=pre.back();
    for(int j=0;j<64;j++){auto p=h.infer(l);h.write(l,p,R{});}
    stats<<id<<','<<l.xorMode<<','<<l.k<<','<<name<<','<<T<<','<<n*(n-1)<<','<<sum<<','<<maxG<<','<<birth<<','<<decay<<','<<regrow<<','<<pr<<','<<con<<','<<peak<<','<<sizeR(h.g)<<','<<sizeR(h.longer)<<'\n';
}
int main(){
    strata<<"song,xor,k,group,level,n,selected,control\n";
    scoreout<<setprecision(12)<<"song,xor,k,arm,t,truth";
    for(string name:{"G","F","R","U","D","B"})scoreout<<','<<name<<"n,"<<name<<"h,"<<name<<"one";
    scoreout<<",pairs,read,control\n";
    stats<<"song,xor,k,arm,T,cap,sumG,peakG,birth,decay,regrow,promote,sumLong,peakLong,G64,long64\n";
    causal<<"song,xor,k,arm,t,a,b,span,stay,exposed,impact,used,uniqueW,novel,first,example,follow,plus,minus,countEq,eq,cutEq,birth,replaced,joint,oldhit\n";
    int rate;
    while(cin>>id>>rate>>n>>T){
        assert(n<40);for(int i=0;i<n;i++)cin>>sy[i];
        I.assign(T+2,{});L.assign(T+2,0);
        for(int t=1;t<=T;t++){
            int m;cin>>m;while(m--){int e;cin>>e;I[t][e/n]|=bit(e%n);}
            cin>>L[t];if(!L[t])L[t]=L[t-1];
        }
        if(!rate)continue;
        for(bool x:{false,true})for(int k:{4,8}){
            run({n,k,k,x,Fixed},"fixed");
            run({n,k,k,x,Short},"noRenew");
            for(int s:{2,4}){
                run({n,k,s,x,Short},"short"+to_string(s));
                run({n,k,s,x,World},"world"+to_string(s));
                run({n,k,s,x,Repeat},"repeat"+to_string(s));
                run({n,k,s,x,Long},"all"+to_string(s));
            }
        }
    }
}
