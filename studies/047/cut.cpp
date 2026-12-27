#define ACTION_LIB
#include "action.cpp"
int main(){
    ofstream o("cut.csv");
    o<<"cut,oldActive,newDerived,drop,at128,at256,actions,exact,oldPersists,newMissing,stableMissing\n";
    for(string cut:{"none","oldRead","newWrite","dropOnly","confirmation","query","afterGap","allOff"}){
        int old=0,fresh=0,lost=0,at128=0,at256=0,n=0,correct=0,fp=0,miss=0,absent=0;
        Triple p={2,3,4};
        do{
            for(int u:{0,1}){
                Run r("active");r.setup(p,"learn");
                auto X=bit(p[u]),Y=bit(p[1-u]),Z=bit(p[2]);
                r.act(u,1,p[2],"learn");r.pause(16);
                r.act(u,0,p[u],"learn");r.pause(256);
                assert(r.g.g[u]==(X|Z));
                r.tick(u,bit(5));
                Law l{N,8,4,true,World};
                auto d=r.g.infer(l);
                assert(d[u]==(X|Y));
                // No other active output or observation. Remove one conclusion once.
                if(cut=="oldRead")d[u]&=~X;
                if(cut=="newWrite")d[u]&=~Y;
                r.g.write(l,d,{});
                if(cut=="afterGap")r.tick();
                old+=!!(r.g.f[u]&X);fresh+=!!(r.g.derived[u]&Y);
                R i{};i[u]=cut=="confirmation"?0:Y;
                if(cut=="allOff")step47(r.g,N,i,"pin");
                else{
                    auto prior=r.g;
                    int drops=step47(r.g,N,i,"active");
                    if(cut=="dropOnly"){
                        r.g.longer[u]|=X;
                        r.g.life[u][p[u]]=prior.life[u][p[u]];
                    }else lost+=drops;
                }
                auto test=[&](int lag){
                    Run t=r;t.pause(lag-3);t.tick(Q,bit(u));
                    auto w=t.g.infer(l);
                    if(cut=="query")w[Q]&=~Y;
                    return w[Q];
                };
                auto got=test(256);
                at128+=test(128)==(Y|Z);at256+=got==(Y|Z);
                n++;correct+=got==(Y|Z);fp+=!!(got&X);miss+=!(got&Y);absent+=!(got&Z);
            }
        }while(next_permutation(p.begin(),p.end()));
        o<<cut<<','<<old<<','<<fresh<<','<<lost<<','<<at128<<','<<at256<<','<<n<<','<<correct<<','<<fp<<','<<miss<<','<<absent<<'\n';
    }
}
