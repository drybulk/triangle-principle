#include "audit.hpp"
// Intervene on only the last action write. Hold the next sensory input fixed.
int main(){
 cout<<"mode,original,replacement,n,originalOpen,replacedOpen,lost,gained,cmdChange\n";
 for(int m:{6,7}){
    auto xs=load("raw/M"+to_string(m)+"absentConfirmON-"+(m==6?"4":"3")+".csv");
    Graph g;int q[5][5][6]={};
    for(int t=0;t<35999;t++){
        stepG(g,xs[t].x,m);
        int a=xs[t].a;
        if(has(g)){
            Vote v[5];bool read[5];
            for(int b=1;b<=4;b++){
                Graph p=g;stepG(p,bit(b),m);stepG(p,xs[t+1].x,m);
                assert(has(p));v[b]=vote(p,xs[t+1].tie0);read[b]=openC(p);
            }
            assert(v[a].pick==xs[t+1].a);
            for(int b=1;b<=4;b++){
                auto &z=q[a][b];z[0]++;z[1]+=read[a];z[2]+=read[b];
                z[3]+=read[a]&&!read[b];z[4]+=!read[a]&&read[b];z[5]+=v[a].pick!=v[b].pick;
            }
        }
        stepG(g,bit(a),m);
    }
    for(int a=1;a<=4;a++)for(int b=1;b<=4;b++){
        cout<<m<<','<<a<<','<<b;for(int v:q[a][b])cout<<','<<v;cout<<'\n';
    }
 }
}
