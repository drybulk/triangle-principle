#include "../061/audit.hpp"
constexpr int N=39;
bool active(const Graph&g,int a,int b){return g.f[a]&bit(b);}
bool drop(const Graph&g,B x,bool miss){
 auto d=changes(project52(g),N,pulse(x),miss,!miss);
 return has(g)&&(d.demote[4]&32);
}
string tape(int m){return "M"+to_string(m)+"absentConfirmON-"+(m==6?"4":"3");}
bool same(const Graph&g,const Graph&h){return !memcmp(&g,&h,sizeof g);}
int main(int argc,char**argv){
 int m=stoi(argv[1]);string path="tmp/"+to_string(m);
 auto xs=load("../061/raw/"+tape(m)+".csv");assert(xs.size()==36000);
 ofstream r(path+".used"),b(path+".factor"),z(path+".guard");
 Graph g,ref;
 int retained=0,reads=0,neutral=0,changed=0,skip=0,roll=0,dem=0,steps=0;
 for(int t=0;t<36000;t++){
    auto [x,a,j]=xs[t];
    auto before=g;
    for(B y:{x,bit(a)}){
        auto q=ref;stepG(ref,y,0);step52(q,N,pulse(y),"absentConfirm");
        assert(same(q,ref));roll++;
    }
    auto apply=[&](B y){
        auto q=g;
        auto d=step60(g,N,pulse(y),"absentConfirm",m);
        bool pred=has(q)&&(y&32)&&(q.g[0]&16)&&!(q.f[0]&16);
        assert(pred==bool(d.demote[4]&32));
        if(has(q)){steps++;dem+=pred;assert(!(y&32)&&has(g));}
        auto base=q;stepG(base,y,0);
        if(!same(base,g))changed++;else skip++;
    };
    apply(x);
    auto at=g;auto v=vote(g,j);assert(v.pick==a);
    bool used=openC(g);
    if(has(g))retained++;
    apply(bit(a));
    if(!used){
        Graph s=before;stepG(s,x,m);auto u=vote(s,j,true);
        stepG(s,bit(u.pick),m);assert(u==v&&same(s,g));neutral++;
    }else{
        reads++;assert(t+1<36000&&a==4&&v.top==8&&active(g,0,4));
        B next=xs[t+1].x;assert(!(next&32));
        auto post=g;stepG(post,next,m);assert(has(post));
        auto synthetic=g;stepG(synthetic,next|32,m);assert(has(synthetic));
        auto off=g;off.f[0]&=~B(16);
        auto no=off;stepG(no,next,m);assert(has(no));
        auto positive=off;stepG(positive,next|32,m);assert(!has(positive));
        auto unchecked=at;stepG(unchecked,16,0);
        assert(active(unchecked,4,5)==active(g,4,5));
        bool hitW=via(g,0,5)&16;
        assert(hitW==openC(g));
        r<<m<<','<<t<<','<<vote(at,j,true).pick<<','<<active(at,0,4)<<','<<drop(at,16,true)<<','<<pc(via(at,4,5))<<','<<active(g,4,5)<<','<<hitW<<','<<next<<','<<drop(g,next,true)<<','<<openC(post)<<','<<drop(g,next,false)<<','<<drop(g,next|32,false)<<','<<drop(off,next,false)<<','<<drop(off,next|32,false)<<'\n';
    }
    if(!has(before)||t==35999)continue;
    B next=xs[t+1].x;
    // s=0 holds internal ticks fixed but omits previous nonsignal sensation.
    for(int s=0;s<2;s++){
        auto state=before;stepG(state,s?x:x&96,m);assert(has(state));
        int mask=0;B piv[5]{};
        Graph act[5];
        for(int u=1;u<=4;u++){
            auto&h=act[u];h=state;stepG(h,bit(u),m);
            piv[u]=via(h,4,5);if(!piv[u])mask|=1<<(u-1);
            if(s&&u==a)assert(same(h,g));
            auto p=h;stepG(p,next,m);
            assert(has(p)&&openC(p)==!piv[u]);
        }
        // For each alternative j construct the 2^3 hybrids from the exact
        // two read rows/columns. Each only changes a distinct set of edges.
        for(int u=1;u<=3;u++){
            auto h=act[u];auto &y=act[4];
            assert(!((h.g[4]^y.g[4])&~(1|bit(u))));
            int outcomes=0;
            for(int set=0;set<8;set++){
                auto p=h;
                if(set&1){ // 4 -> 0
                    for(auto r:{&Graph::g,&Graph::f})(p.*r)[4]=((h.*r)[4]&~B(1))|((y.*r)[4]&1);
                }
                if(set&2)for(auto r:{&Graph::g,&Graph::f})(p.*r)[4]=((p.*r)[4]&1)|((y.*r)[4]&~B(1)); // other outgoing storage and activation
                if(set&4)p.f[u]=(p.f[u]&~B(32))|(y.f[u]&32); // u -> 5
                B pv=via(p,4,5);
                if(set==7)assert(pv==piv[4]);
                if(!pv)outcomes|=1<<set;
            }
            b<<m<<','<<t<<','<<bool(x&~B(96))<<','<<s<<','<<u<<','<<mask<<','<<outcomes<<','<<piv[u]<<','<<piv[4]<<","<<((h.g[4]^y.g[4])>>u&1)<<"\n";
        }
    }
 }
 assert(reads==(m==6?1683:746)&&steps==2*retained-1&&!dem&&changed&&skip);
 z<<m<<','<<retained<<','<<steps<<','<<dem<<','<<reads<<','<<neutral<<','<<changed<<','<<skip<<','<<roll<<'\n';
}
