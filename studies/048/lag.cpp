#define ACTION_LIB
#include "../047/action.cpp"

// Experimental forks, not a new deployed engine. History is held by the evaluator.
// Each raw F is the set actually written and still alive at the end of the tick.
struct Arm {string name; int read,demote; bool receiptOnly=false,cutEcho=false;};
struct Counts {
    int exact[3]{},allSix=0;
    int oldL=0,oldF=0,oldEligible=0,oldDrop=0,newD=0,newL=0,stableDrop=0;
    int echo=0;
};
bool equalGraph(const Graph& a,const Graph& b){
    return a.g==b.g&&a.f==b.f&&a.derived==b.derived&&a.longer==b.longer
        && !memcmp(a.life,b.life,sizeof a.life);
}
struct Fork{
    Graph g;
    Arm arm;
    Counts &counts;
    array<R,4> history{}; // offsets 2..5, intersected with survivors across the interval
    Fork(Arm spec, Counts &sum):arm(spec),counts(sum){
        Run start("active");
        start.setup({2,3,4},"learn"); // same learned contacts in every fork, 16 quiet ticks
        g=start.g;assert(g.f==R{});
    }
    R window(int width)const{
        R w=g.f;
        for(int r=0;r<width-1;r++)
            for(int j=0;j<N;j++)w[j]|=history[r][j];
        return w;
    }
    void tick(int source=0,B input=0,bool receipt=false,B old=0,bool blank=false){
        bool use=!arm.receiptOnly||receipt;
        R i{};i[source]=input;
        R test=window(use?arm.demote:1);
        R read=window(use?arm.read:1);
        B drop=input?(test[source]&g.longer[source]&~input):0;
        Graph out=g;out.f=read;
        if(blank){
            // Remove only repeated response writes during an inserted blank, leaving the
            // first reactivation and the evaluator's diagnostic history unchanged.
            if(arm.cutEcho)out.f[source]&=~(bit(5)|bit(6));
            counts.echo+=__builtin_popcountll(out.infer({N,8,4,true,World})[source]&outcomes);
        }
        step47(out,N,i,"pin");
        EACH(j,drop){out.longer[source]&=~bit(j);out.life[source][j]=8;}
        if(arm.name=="base"){
            Graph ref=g;
            step47(ref,N,i,"active");
            assert(equalGraph(ref,out));
        }
        if(old){ // only first reversal at M, two actions per order
            counts.oldL+=!!(g.longer[source]&old);
            counts.oldF+=!!(g.f[source]&old);
            counts.oldEligible+=!!(test[source]&old);
            counts.oldDrop+=!!(drop&old);
            counts.newD+=!!(g.derived[source]&input);
            counts.newL+=!!(out.longer[source]&input);
            counts.stableDrop+=!!(drop&bit(4));
        }
        for(int r=3;r>=0;r--)for(int j=0;j<N;j++)
            history[r][j]=(r?history[r-1][j]:g.f[j])&out.g[j];
        g=out;
    }
};
int main(){
    ofstream out("lag.csv");
    out<<"arm,spacing,extraBlank,exact0,exact1,exact2,allSix,oldL,oldF,oldEligible,oldDrop,newD,newL,stableDrop,echo\n";
    vector<Arm> arms={{"base",1,1},{"receiptRead",2,1,true},{"receiptDrop",1,2,true},
        {"receiptBoth",2,2,true},{"read2",2,1},{"drop2",1,2},{"both2",2,2},
        {"read2Cut",2,1,false,true},{"both2Cut",2,2,false,true},
        {"drop4",1,4},{"drop5",1,5}};
    for(auto arm:arms)for(int space=0;space<=16;space++)for(int gap=0;gap<=5;gap++){
        Counts c;
        array<int,4> seq={0,1,2,3};
        do{
            Fork run(arm,c);bool all=true;
            for(int ph=0;ph<3;ph++){
                for(int j=0;j<4;j++){
                    if(ph||j)for(int t=0;t<space;t++)run.tick();
                    int u=seq[j]/2,slot=seq[j]%2;
                    run.tick(u,bit(5+slot));run.tick();
                    for(int t=0;t<gap;t++)run.tick(u,0,false,0,true);
                    run.tick(u,bit(slot?4:2+(u^(ph%2))),true,ph==1&&!slot?bit(2+u):0);
                }
                // Same probe at delta=256, without changing the original course.
                Fork probe=run;
                for(int j=0;j<253;j++){
                    probe.tick();
                    // Five consecutive empty activity sets in a stationary graph
                    // imply an exact fixed point under this null input.
                    if(j>=8&&probe.window(5)==R{}&&probe.g.g==probe.g.longer)break;
                }
                Graph before=probe.g;probe.tick();
                assert(equalGraph(before,probe.g)&&probe.g.f==R{});
                for(int u:{0,1}){
                    Fork test=probe;
                    test.tick(Q,bit(u));test.tick();
                    B truth=bit(4)|bit(2+(u^(ph%2)));
                    bool ok=(test.g.g[Q]&~bit(u))==truth;
                    all&=ok;c.exact[ph]+=ok;
                }
            }
            c.allSix+=all;
        }while(next_permutation(seq.begin(),seq.end()));
        if(space==16&&gap==1){
            assert(c.oldL==48&&c.newD==48&&c.newL==48&&c.stableDrop==0);
            bool echo=arm.read==2&&!arm.receiptOnly&&!arm.cutEcho;
            assert(c.echo==(echo?432:0));
            assert(c.oldF==(echo?48:0));
            assert(c.oldDrop==((echo||arm.demote>=2)?48:0));
            assert(c.allSix==((echo||arm.demote>=2)?24:0));
        }
        out<<arm.name<<','<<space<<','<<gap;
        for(auto v:{c.exact[0],c.exact[1],c.exact[2],c.allSix,c.oldL,c.oldF,c.oldEligible,
                    c.oldDrop,c.newD,c.newL,c.stableDrop,c.echo})out<<','<<v;
        out<<'\n';
    }
}
