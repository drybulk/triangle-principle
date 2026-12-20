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
int n,k,rule,mode,fb;
const char* names[]={"active","both"};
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
    Rows g=graph(s), used(n), second(n), fire=obs;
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
                second[j]|=z;
            }
        }
    }
    if(proposed)*proposed=fire;
    State out(k+1,Rows(n));
    for(int i=0;i<n;i++){
        Bits raw=fire[i];
        if(fb==1) fire[i]|=second[i]&~f[i];
        if(fb==2 || fb==4) fire[i]&=~used[i];
        if(fb==3) fire[i]&=~(used[i]&f[i]);
        if(fb==4) fire[i]|=obs[i];
        loss.obs+=__builtin_popcountll(obs[i]&~fire[i]);
        loss.candidate+=__builtin_popcountll(raw^fire[i]);
        Bits reset=mode?fire[i]|used[i]:fire[i];
        out[k][i]=reset;
        for(int t=2;t<=k;t++) out[t-1][i]=s[t][i]&~reset;
        out[0][i]=fire[i];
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
const char* feedback[]={"base","ignite","suppress","active_only","protect"};
int main(int argc,char**argv){
    ofstream o(argc>1?argv[1]:"pilot.csv");
    o<<"rate,rule,k,mode,feedback,song,tc,onset,period,gmin,gmax,fmin,fmax,gperiod,fperiod,wperiod,proposal_period,readback_period,missed_obs,changes,cycle_changes,wmin,wmax,realized_period,reused_period\n";
    int rate,id,T;
    while(cin>>rate>>id>>n>>T){
        assert(n<64);
        vector<Rows> score(T,Rows(n));
        Rows tc(n);
        for(auto& frame:score)
            for(int i=0;i<n;i++){cin>>frame[i]; tc[i]|=frame[i];}
        for(int j=0;j<n;j++) for(int i=0;i<n;i++) if(tc[i]>>j&1) tc[i]|=tc[j];
        for(int i=0;i<n;i++)tc[i]&=~(Bits(1)<<i);
        for(int r:{5,6,3})for(int life:{2,3,4,5,6,8})for(mode=0;mode<2;mode++)for(fb=0;fb<5;fb++){
            rule=r;k=life*rate/4;
            State s(k+1,Rows(n));Loss loss;
            for(auto& obs:score)s=tick(s,obs,loss);
            o<<rate<<','<<rule<<','<<k<<','<<names[mode]<<','<<feedback[fb]<<','<<id<<','<<count_edges(tc);
            try{
                Orbit a(s);
                vector<Rows> G,F,W,P,U;
                int lo=9999,hi=0,fl=9999,fh=0,wl=999999,wh=0;
                Loss cyc;
                for(auto& q:a.phases){
                    W.emplace_back(n*n);P.emplace_back(); U.emplace_back(n);
                    tick(q,Rows(n),cyc,&W.back(),&P.back());
                    auto g=graph(q);G.push_back(g);F.push_back(q[0]);
                    int b=count_edges(g),c=count_edges(q[0]),w=count_edges(W.back());
                    lo=min(lo,b);hi=max(hi,b);fl=min(fl,c);fh=max(fh,c);wl=min(wl,w);wh=max(wh,w);
                    for(int i=0;i<n;i++) for(int j=0;j<n;j++){
                        Bits z=W.back()[i*n+j];
                        if(z){U.back()[i]|=Bits(1)<<j;U.back()[j]|=z;}
                    }
                }
                // Handoff: a conclusion at t occurs as a premise at t+1.
                for(size_t t=0;t<U.size();t++)for(int i=0;i<n;i++)
                    U[t][i]&=P[(t+P.size()-1)%P.size()][i];
                int wp=period(W);
                vector<Rows> reuse=W;
                for(size_t t=0;t<W.size();t++)for(int i=0;i<n;i++)for(int j=0;j<n;j++){
                    size_t next=(t+1)%W.size();
                    W[t][i*n+j]&=F[next][i];
                    reuse[t][i*n+j]=W[t][i*n+j]&U[next][i];
                }
                o<<','<<a.onset<<','<<G.size()<<','<<lo<<','<<hi<<','<<fl<<','<<fh<<','<<period(G)<<','<<period(F)<<','<<wp<<','<<period(P)<<','<<period(U)<<','<<loss.obs<<','<<loss.candidate<<','<<cyc.candidate<<','<<wl<<','<<wh<<','<<period(W)<<','<<period(reuse)<<'\n';
            }catch(const runtime_error&){o<<",-1,0,,,,,,,,,,,,,,,,\n";}
        }
        o.flush();
    }
}
