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
int n,k,rule,mode,fb,gate;
const char* gates[]={"all","single","multi"};
const char* names[]={"active","both"};
int count_edges(const Rows& a){
    int s=0; for(auto m:a) s+=__builtin_popcountll(m); return s;
}
Rows graph(const State& s){
    Rows g(n);
    for(int t=1;t<=k;t++) for(int i=0;i<n;i++) g[i]|=s[t][i];
    return g;
}
struct Loss {long obs=0, candidate=0, novel=0; int t=0, last=0,last_new=0;};
State tick(const State& s,const Rows& obs,Loss& loss, Rows* witnesses=nullptr, Rows* proposed=nullptr,bool freeze=false){
    ++loss.t; auto prev=loss.candidate;
    Rows g=graph(s), used(n), second(n), affected(n), fire=obs;
    const Rows& f=s[0];
    for(int i=0;i<n;i++){
        Bits seen=0, multi=0, fresh_row[64];
        Bits left=rule==5?f[i]:g[i];
        for(Bits m=left;m;m&=m-1){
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
            Bits fresh=fresh_row[j]=z&~g[i];
            multi|=seen&fresh;
            seen|=fresh;
        }
        if(!seen)continue;
        loss.last_new=loss.t;
        Bits allow=gate==0?seen:gate==1?seen&~multi:multi;
        for(Bits m=left;m;m&=m-1){
            int j=__builtin_ctzll(m);
            Bits fresh=fresh_row[j];
            loss.novel+=__builtin_popcountll(fresh);
            if((fresh&=allow)){
                second[j]|=fresh;
                affected[i]|=Bits(1)<<j;
                affected[j]|=fresh;
            }
        }
    }
    if(proposed)*proposed=fire;
    State out(k+1,Rows(n));
    for(int i=0;i<n;i++){
        Bits raw=fire[i];
        if(fb==1) fire[i]|=second[i]&~f[i];
        if(fb==2 || fb==4) fire[i]&=~affected[i];

        if(fb==4) fire[i]|=obs[i];
        loss.obs+=__builtin_popcountll(obs[i]&~fire[i]);
        loss.candidate+=__builtin_popcountll(raw^fire[i]);
        Bits reset=mode?fire[i]|used[i]:fire[i];
        if(freeze)reset|=g[i];
        out[k][i]=reset;
        for(int t=2;t<=k;t++) out[t-1][i]=s[t][i]&~reset;
        out[0][i]=fire[i];
    }
    if(prev!=loss.candidate)loss.last=loss.t;
    return out;
}
struct Orbit {
    vector<State> phases;
    int onset;
    Loss loss;
    Orbit(State s,bool freeze=false){
        map<State,int> seen;
        Rows zero(n);
        while(!seen.count(s)){
            if(seen.size()>=10000) throw runtime_error("unresolved");
            seen.emplace(s,phases.size());
            phases.push_back(s);
            s=tick(s,zero,loss,nullptr,nullptr,freeze);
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
#ifndef REPLAY
int main(int argc,char**argv){
    ofstream o(argc>1?argv[1]:"pilot.csv");
    o<<"rate,rule,k,mode,feedback,song,tc,onset,period,gmin,gmax,fmin,fmax,gperiod,fperiod,wperiod,proposal_period,readback_period,missed_obs,changes,cycle_changes,wmin,wmax,realized_period,reused_period,cycle_fresh,last_change,last_novel,score_length,freeze_min,freeze_max,freeze_same,off_min,off_max,off_same,gate\n";
    int rate,id,T;
    while(cin>>rate>>id>>n>>T){
        assert(n<64);
        vector<Rows> score(T,Rows(n));
        Rows tc(n);
        for(auto& frame:score)
            for(int i=0;i<n;i++){cin>>frame[i]; tc[i]|=frame[i];}
        for(int j=0;j<n;j++) for(int i=0;i<n;i++) if(tc[i]>>j&1) tc[i]|=tc[j];
        for(int i=0;i<n;i++)tc[i]&=~(Bits(1)<<i);
        for(int r:{5,6,3})for(int life:{2,3,4,5,6,8})for(mode=0;mode<2;mode++)for(int trial:{1,2,4})for(gate=0;gate<3;gate++){
            fb=trial;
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
                int low[2]={0,0}, high[2]={0,0}, same[2]={0,0};
                if(wp>2)for(int test=0;test<2;test++){
                    low[test]=10001;
                    if(test==1)fb=0;
                    for(const auto& q:a.phases){
                        int d=-1;
                        try{
                            Orbit v(q,test==0);
                            vector<Rows> tri;
                            Loss ignored;
                            for(auto& state:v.phases){
                                tri.emplace_back(n*n);
                                tick(state,Rows(n),ignored,&tri.back());
                            }
                            d=period(tri);
                        }catch(const runtime_error&){}
                        low[test]=min(low[test],d);
                        high[test]=max(high[test],d);
                        same[test]+=d==wp;
                    }
                    fb=trial;
                }
                int last=a.loss.last ? T+a.loss.last : loss.last;
                int last_new=a.loss.last_new ? T+a.loss.last_new : loss.last_new;
                o<<','<<a.onset<<','<<G.size()<<','<<lo<<','<<hi<<','<<fl<<','<<fh<<','<<period(G)<<','<<period(F)<<','<<wp<<','<<period(P)<<','<<period(U)<<','<<loss.obs<<','<<loss.candidate<<','<<cyc.candidate<<','<<wl<<','<<wh<<','<<period(W)<<','<<period(reuse)<<','<<cyc.novel<<','<<last<<','<<last_new<<','<<T;
                for(int i=0;i<2;i++)o<<','<<low[i]<<','<<high[i]<<','<<same[i];
                o<<','<<gates[gate]<<'\n';
            }catch(const runtime_error&){o<<",-1,0"<<string(27,',')<<gates[gate]<<"\n";}
        }
        o.flush();
    }
}

#endif
