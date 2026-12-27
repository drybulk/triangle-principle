#define ACTION_LIB
#include "action.cpp"

int numless(int seen,int expected){return __builtin_popcount(expected&~seen);}
bool same(const Graph&u,const Graph&v){
    return u.g==v.g && u.longer==v.longer && u.f==v.f && u.derived==v.derived &&
           !memcmp(u.life,v.life,sizeof u.life);
}
int main(){
    ofstream o("context.csv"),w("timing.csv");
    o<<"changeMask,stableMask,exact0,exact1,exact2,allSix,alignedAbsent,alignedExtra\n";
    w<<"spacing,extraBlank,exact0,exact1,exact2,allSix\n";
    // Relabel x,y,z to 2,3,4. Every possible incidence pattern on the two contact nodes.
    for(int trial=0;trial<64+17*6;trial++){
        int space=trial<64?16:(trial-64)/6;
        int gap=trial<64?0:(trial-64)%6;
        int masks[]={trial<64?trial%8:3,trial<64?trial/8:4};
        int ok[3]={},all=0;
        array<int,4> order={0,1,2,3};
        do{
            Run r("active");
            for(int slot=0;slot<2;slot++)
                for(int j=0;j<3;j++)if(masks[slot]&(1<<j))r.teach(5+slot,2+j);
            bool success=true;
            for(int phase=0;phase<3;phase++){
                for(int k=0;k<4;k++){
                    if(phase||k)r.pause(space);
                    int u=order[k]/2,slot=order[k]%2;
                    r.tick(u,bit(5+slot));r.tick();r.pause(gap);
                    r.tick(u,bit(slot?4:2+(u^(phase%2))));
                }
                Run end=r;end.pause(253);
                Graph prior=end.g;end.tick();
                assert(same(prior,end.g));
                for(int u:{0,1}){
                    B truth=bit(4)|bit(2+(u^(phase%2)));
                    Graph fork=end.g;R i{};i[Q]=bit(u);
                    step47(fork,N,i,"active");
                    auto p=fork.infer({N,8,4,true,World});
                    assert(!fork.g[Q] || fork.g[Q]==bit(u));
                    bool correct=p[Q]==truth;
                    ok[phase]+=correct;success&=correct;
                    // Feed the actual delayed result only after scoring, in a disposable fork.
                    step47(fork,N,{},"active");i[Q]=truth;step47(fork,N,i,"active");
                }
            }
            all+=success;
        }while(next_permutation(order.begin(),order.end()));
        if(trial<64){
            o<<masks[0]<<','<<masks[1]<<','<<ok[0]<<','<<ok[1]<<','<<ok[2]<<','<<all<<','
             <<numless(masks[0],3)+numless(masks[1],4)<<','<<numless(3,masks[0])+numless(4,masks[1])<<'\n';
        }else w<<space<<','<<gap<<','<<ok[0]<<','<<ok[1]<<','<<ok[2]<<','<<all<<'\n';
    }
}
