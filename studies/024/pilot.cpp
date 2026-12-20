#include <algorithm>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>
using namespace std;
using Bits=uint64_t;
using Rows=vector<Bits>;
using State=vector<Rows>; // 0: active, 1..k: disjoint remaining lifetimes
int n,k,rule,mode;
const char* names[]={"active","read","both","reinsert"};
int count_edges(const Rows& a){
    int s=0; for(auto m:a) s+=__builtin_popcountll(m); return s;
}
Rows graph(const State& s){
    Rows g(n);
    for(int t=1;t<=k;t++) for(int i=0;i<n;i++) g[i]|=s[t][i];
    return g;
}
struct Loss {long obs=0, candidate=0;};
State tick(const State& s,const Rows& obs,Loss& loss, Rows* witnesses=nullptr, Rows* proposed=nullptr){
    Rows g=graph(s), used(n), fire=obs;
    const Rows& f=s[0];
    for(int i=0;i<n;i++){
        for(Bits m=rule==5?f[i]:g[i];m;m&=m-1){
            int j=__builtin_ctzll(m);
            Bits bit=Bits(1)<<j;
            Bits z=rule==5?g[j]:rule==6?f[j]:(f[i]&bit?g[j]^f[j]:f[j]);
            z &= ~(Bits(1)<<i);
            if(witnesses) (*witnesses)[i*n+j]=z;
            if(z){
                fire[i]|=z;
                used[i]|=bit;
                used[j]|=z;
            }
        }
    }
    if(proposed)*proposed=fire;
    State out(k+1,Rows(n));
    for(int i=0;i<n;i++){
        Bits reset=mode==0?fire[i]:mode==2?fire[i]|used[i]:used[i]|(fire[i]&~g[i]);
        if(mode==3) reset|=s[1][i]&fire[i];
        out[k][i]=reset;
        for(int t=2;t<=k;t++) out[t-1][i]=s[t][i]&~reset;
        Bits drop=s[1][i]&~reset;
        out[0][i]=fire[i]&~drop;
        loss.obs+=__builtin_popcountll(obs[i]&drop);
        loss.candidate+=__builtin_popcountll(fire[i]&drop);
    }
    return out;
}
struct Orbit {
    vector<State> phases;
    int onset;
    Loss loss;
    Orbit(State s){
        map<State,int> seen;
        Rows zero(n);
        while(!seen.count(s)){
            if(seen.size()>=10000) throw runtime_error("unresolved");
            seen.emplace(s,phases.size());
            phases.push_back(s);
            s=tick(s,zero,loss);
        }
        onset=seen.at(s);
        phases.erase(phases.begin(),phases.begin()+onset);
    }
};
int period(const vector<Rows>& x){
    int p=x.size();
    for(int d=1;d<p;d++) if(p%d==0 && equal(x.begin()+d,x.end(),x.begin()))return d;
    return p;
}
Bits origins(const Rows& f){
    Bits r=0;for(int i=0;i<n;i++) if(f[i])r|=Bits(1)<<i;return r;
}
Rows transpose(const Rows& a){
    Rows z(n);
    for(int i=0;i<n;i++) for(Bits m=a[i];m;m&=m-1)z[__builtin_ctzll(m)]|=Bits(1)<<i;
    return z;
}
int main(){
    ofstream o("pilot.csv");
    o<<"rate,rule,k,mode,song,tc,onset,period,gmin,gmax,fmin,fmax,gperiod,fperiod,static_passive,quiet_origin,obs,missed_obs,dropped_score,dropped_quiet,dropped_cycle,full_active,cut_lost,cut_all,witness_period,proposal_period,switch_fperiod,max_edge_period,birth_period,reused_birth_period,long_read_edges\n";
    int rate,id,T;
    while(cin>>rate>>id>>n>>T){
        assert(n<64);
        vector<Rows> score(T,Rows(n));
        Rows tc(n);int incoming=0;
        for(auto& frame:score){
            for(int i=0;i<n;i++){cin>>frame[i]; tc[i]|=frame[i];}
            incoming+=count_edges(frame);
        }
        for(int j=0;j<n;j++) for(int i=0;i<n;i++) if(tc[i]>>j&1) tc[i]|=tc[j];
        for(int i=0;i<n;i++)tc[i]&=~(Bits(1)<<i);
        for(int r:{5,6,3})for(int life:{2,3,4,5,6,8})for(mode=0;mode<4;mode++){
            rule=r;k=life*rate/4;
            State s(k+1,Rows(n));Loss loss;
            for(auto& obs:score)s=tick(s,obs,loss);
            Orbit a(s);
            vector<Rows> G,F,W,P,B,U; Rows read_any(n);
            Rows always=tc,ever(n);
            int lo=9999,hi=0,fl=9999,fh=0,full=0;
            Loss cyc;
            for(auto& q:a.phases){
                W.emplace_back(n*n);P.emplace_back();
                tick(q,Rows(n),cyc,&W.back(),&P.back());
                auto g=graph(q);G.push_back(g);F.push_back(q[0]);
                int b=count_edges(g),c=count_edges(q[0]);
                lo=min(lo,b);hi=max(hi,b);fl=min(fl,c);fh=max(fh,c);
                full+=b>0 && b==c;
                for(int i=0;i<n;i++){always[i]&=g[i];ever[i]|=q[0][i];}
            }
            for(int i=0;i<n;i++)always[i]&=~ever[i];
            if(rule==6){always=transpose(always);ever=transpose(ever);}
            int quiet=0,lost=0,all=0;
            // G3 and its transpose: delete one passive edge once at cycle entry.
            if(rule!=3)for(int i=0;i<n;i++)if(!ever[i]){
                for(Bits m=always[i];m;m&=m-1){
                    quiet++;
                    int j=__builtin_ctzll(m);
                    State cut=a.phases.front();
                    for(int t=1;t<=k;t++)cut[t][rule==5?i:j]&=~(Bits(1)<<(rule==5?j:i));
                    Orbit alt(cut);
                    Bits left=0;
                    for(auto& q:alt.phases)left|=origins(rule==5?q[0]:transpose(q[0]));
                    lost+=(origins(ever)&~left)!=0;
                    all+=left==0;
                }
            }
            for(auto& w:W) for(int i=0;i<n;i++) for(int j=0;j<n;j++){
                Bits z=w[i*n+j];
                if(z){read_any[i]|=Bits(1)<<j; read_any[j]|=z;}
            }
            for(size_t t=0;t<G.size();t++){
                Rows born(n),reused(n);
                for(int i=0;i<n;i++){
                    born[i]=P[t][i]&~G[t][i];
                    reused[i]=born[i]&read_any[i];
                }
                B.push_back(born); U.push_back(reused);
            }
            int sw=0,maxedge=1,long_read=0;
            if(mode==1){
                mode=3;
                Orbit alt(a.phases.front());
                mode=1;
                vector<Rows> B;
                for(auto& q:alt.phases)B.push_back(q[0]);
                sw=period(B);
            }
            if(F.size()>1)for(int i=0;i<n;i++)for(int j=0;j<n;j++){
                Rows bits;
                for(auto& f:F)bits.push_back((f[i]>>j)&1);
                int d=1;
                for(;d<(int)bits.size();d++)
                    if(bits.size()%d==0 && equal(bits.begin()+d,bits.end(),bits.begin()))break;
                maxedge=max(maxedge,d);
                long_read+=d>2 && (read_any[i]>>j&1);
            }
            o<<rate<<','<<rule<<','<<k<<','<<names[mode]<<','<<id<<','<<count_edges(tc)<<','<<a.onset<<','<<G.size()<<','<<lo<<','<<hi<<','<<fl<<','<<fh<<','<<period(G)<<','<<period(F)<<','<<count_edges(always)<<','<<(rule==3?-1:quiet)<<','<<incoming<<','<<loss.obs<<','<<loss.candidate<<','<<a.loss.candidate<<','<<cyc.candidate<<','<<full<<','<<lost<<','<<all<<','<<period(W)<<','<<period(P)<<','<<sw<<','<<maxedge<<','<<period(B)<<','<<period(U)<<','<<long_read<<'\n';
        }
    }
}
