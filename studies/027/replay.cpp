// Replay one observed history. Each intervention lasts a single tick.
// Only the activity bit changes; stored edges and residual lifetimes are identical.
#define REPLAY
#include "pilot.cpp"
#include <set>
struct Stats {
    long both_break=0,both_same=0,matched_tests=0,matched_break=0,matched_same=0,events=0, paths=0, eligible=0, pairs=0, tests=0, broken=0,
         same=0, alive_same=0, any=0, any_same=0, shifted=0, unresolved=0;
};
int main(int argc,char**argv){
    assert(argc==2);
    ofstream o(argv[1]);
    int rate,id,T,onset,p,wp;
    gate=0;
    while(cin>>rate>>id>>n>>T>>rule>>k>>mode>>fb>>onset>>p>>wp){
        vector<Rows> obs(T+onset+p,Rows(n));
        for(int t=0;t<T;t++)for(auto& m:obs[t])cin>>m;
        vector<State> states{State(k+1,Rows(n))};
        Loss loss;
        for(auto& v:obs)states.push_back(tick(states.back(),v,loss));
        assert(states.back()==states[T+onset]);
        set<Rows> original;
        for(int j=0;j<p;j++)original.insert(graph(states[T+onset+j]));
        Stats tally[3][2];
        for(int t=0;t<T+onset+p;t++){
            Rows w(n*n),raw;
            State normal=tick(states[t],obs[t],loss,&w,&raw);
            Rows g=graph(states[t]);
            vector<vector<int>> mids(n*n);
            vector<int> refs(n*n);
            for(int i=0;i<n;i++)for(int j=0;j<n;j++)
                for(Bits m=w[i*n+j]&~g[i];m;m&=m-1){
                    int z=__builtin_ctzll(m);
                    mids[i*n+z].push_back(j);
                    if(fb==2) refs[i*n+j]++;
                    refs[j*n+z]++;
                }
            int stage=t<T?0:t<T+onset?1:2;
            long totals[2][3]={};
            for(int e=0;e<n*n;e++){
                auto& via=mids[e];if(via.empty())continue;
                Stats& v=tally[stage][via.size()>1];
                auto& stats=totals[via.size()>1];
                v.events++;v.paths+=via.size();
                vector<int> edits;
                int effective_paths=0;
                for(int j:via){
                    auto prior=edits.size();
                    for(int edge:{(e/n)*n+j,j*n+e%n}){
                        int a=edge/n,b=edge%n;
                        if(refs[edge]==1 && ((raw[a]^normal[0][a])>>b&1)
                           && (fb==2||a==j)) edits.push_back(edge);
                    }
                    effective_paths+=edits.size()!=prior;
                }
                v.eligible+=effective_paths>0;
                v.pairs+=effective_paths>1;
                set<int> breaks, matches;
                for(int edge:edits){
                    State s=normal;
                    s[0][edge/n]^=Bits(1)<<(edge%n);
                    v.tests++; stats[0]++;
                    int mid=edge/n==e/n?edge%n:edge/n;
                    bool merged=false;
                    for(int h=t+1;h<T+onset;h++){
                        s=tick(s,obs[h],loss);
                        if(s==states[h+1]){merged=true;break;}
                    }
                    if(merged)continue;
                    try{
                        Orbit other(s);
                        vector<Rows> W;
                        set<Rows> graphs;
                        for(auto& q:other.phases){
                            W.emplace_back(n*n);
                            tick(q,Rows(n),loss,&W.back());
                            graphs.insert(graph(q));
                        }
                        int d=period(W);
                        v.shifted+=d!=wp;
                        if(d<=2){
                            v.broken++;stats[1]++;breaks.insert(mid);
                            if(graphs==original){
                                v.same++;stats[2]++;matches.insert(mid);
                                v.alive_same+=effective_paths>1;
                            }
                        }
                    }catch(const runtime_error&){v.unresolved++;}
                }
                v.any+=!breaks.empty();v.any_same+=!matches.empty();
                v.both_break+=breaks.size()>1;v.both_same+=matches.size()>1;
            }
            if(totals[0][0] && totals[1][0])for(int type=0;type<2;type++){
                Stats& v=tally[stage][type];
                v.matched_tests+=totals[type][0];v.matched_break+=totals[type][1];v.matched_same+=totals[type][2];
            }
        }
        for(int i=0;i<3;i++)for(int j=0;j<2;j++){
            auto& v=tally[i][j];
            o<<rate<<','<<rule<<','<<k<<','<<names[mode]<<','<<feedback[fb]<<','<<id<<','<<wp<<','<<original.size()<<','<<i<<','<<j<<','<<v.events<<','<<v.paths<<','<<v.eligible<<','<<v.pairs<<','<<v.tests<<','<<v.broken<<','<<v.same<<','<<v.alive_same<<','<<v.any<<','<<v.any_same<<','<<v.shifted<<','<<v.unresolved<<','<<v.both_break<<','<<v.both_same<<','<<v.matched_tests<<','<<v.matched_break<<','<<v.matched_same<<'\n';
        }
        o.flush();
    }
}
