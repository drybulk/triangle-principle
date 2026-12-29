#include "audit.hpp"
int main(int argc,char**argv){
 int m=stoi(argv[1]);string arm="M"+to_string(m)+"absentConfirmON-"+(m==6?"4":"3");
 auto xs=load("raw/"+arm+".csv");assert(xs.size()==36000);
 Graph g,rollback;vector<Graph> window(17);int n=0,k=0,z=0,inert=0;
 ofstream out("tmp/"+arm+".phase"), donor("tmp/"+to_string(m)+".bin",ios::binary);
 ofstream transitions("tmp/"+arm+".choice"),tail("tmp/"+arm+".tail");
 map<tuple<int,int,int,int>,int> counts;
 for(int t=0;t<36000;t++){
    auto [x,a,j]=xs[t];window[t%17]=g;
    B piv=via(g,4,5);
    bool kept=has(g);
    if(kept){donor.write((char*)&g,sizeof(g));donor.write((char*)&j,sizeof(j));}
    auto before=g;stepG(g,x,m);
    auto v=vote(g,j),u=vote(g,j,true);
    assert(v.pick==a);
    auto cmp=before;stepG(cmp,x,m);
    auto masked=vote(cmp,j,true);
    assert(masked==u&&!memcmp(&g,&cmp,sizeof g));
    stepG(cmp,bit(masked.pick),m);
    if(!openC(g))assert(v==u);
    if(has(g)){
        n++;k+=openC(g);z+=v.pick!=u.pick;
        counts[{u.top,v.top,u.pick,v.pick}]++;
        assert(bool(piv)==!openC(g));
        auto b=before;stepG(b,0,m);
        assert(vote(b,j)==v&&openC(b)==openC(g));
        out<<m<<','<<t<<','<<kept<<','<<x<<','<<xs[t-1].x<<','<<xs[t-1].a<<','<<piv<<','<<pc(piv)<<','<<openC(g)<<','<<v.pick<<','<<u.pick<<','<<v.top<<','<<u.top;
        for(int h:{1,2,4,8,16})for(int cond=1;cond<=3;cond++){
            if(!has(window[(t-h)%17])){out<<",-1";continue;}
            auto q=window[(t-h)%17];
            for(int i=t-h;i<t;i++){
                stepG(q,cond&1?xs[i].x&96:xs[i].x,m);
                stepG(q,cond&2?0:bit(xs[i].a),m);
            }
            stepG(q,x,m);assert(has(q));
            out<<','<<openC(q);
        }
        out<<'\n';
        if(n==1){
            // start after executing the original action in the promotion tick
            for(int cond=0;cond<3;cond++){
                Graph q=g;stepG(q,bit(a),m);
                map<string,int> first;int read=0;
                for(int h=t+1;h<36000;h++){
                    if(cond==0){
                        string bytes((char*)&q,sizeof q);
                        if(first.count(bytes)){tail<<m<<','<<cond<<','<<h-t-1<<','<<read<<','<<first[bytes]-t-1<<','<<h-first[bytes]<<'\n';break;}
                        first[bytes]=h;
                    }
                    stepG(q,cond==2?xs[h].x:0,m);
                    read+=openC(q);
                    stepG(q,cond==1?bit(xs[h].a):0,m);
                    if(h==35999)tail<<m<<','<<cond<<','<<h-t<<','<<read<<",-1,0\n";
                }
            }
        }
    }
    stepG(g,bit(a),m);
    if(v==u){assert(!memcmp(&g,&cmp,sizeof g));inert++;}
    for(B y:{x,bit(a)}){
        auto ref=rollback;stepG(rollback,y,0);
        step52(ref,39,pulse(y),"absentConfirm");assert(!memcmp(&ref,&rollback,sizeof ref));
    }
 }
 for(auto [key,c]:counts){auto [a,b,d,e]=key;transitions<<m<<','<<a<<','<<b<<','<<d<<','<<e<<','<<c<<'\n';}
 cerr<<m<<" n "<<n<<" open "<<k<<" changed "<<z<<" unchanged "<<inert<<endl;
 assert(n==(m==6?21166:14472)&&k==(m==6?1683:746)&&z==(m==6?1433:651));
}
