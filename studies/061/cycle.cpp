#include "audit.hpp"
template<class T>int period(const vector<T>&v){
    int n=v.size();for(int p=1;p<=n;p++)if(n%p==0){
        bool same=true;for(int i=p;i<n;i++)same&=v[i]==v[i-p];
        if(same)return p;
    }abort();
}
int main(){
 cout<<"mode,decisionStart,transientBeats,statePeriod,Wperiod,readPeriod,opened,periodDecisions,readsAtDecisions,Gperiod,Fperiod,readEdgesPeriod\n";
 for(int m:{6,7}){
    Graph g;ifstream in("tmp/"+to_string(m)+".bin",ios::binary);
    assert(in.read((char*)&g,sizeof g));
    map<string,int> seen;
    for(int k=0;k<100000;k++){
        string key((char*)&g,sizeof g);
        if(!seen.emplace(key,k).second){
            int t=seen[key],p=k-t;
            vector<R> G,F,read;vector<vector<B>> W;vector<int> readable;
            for(int j=0;j<p;j++){
                vector<B> tri;G.push_back(g.g);F.push_back(g.f);R r{};g.infer({39,8,4,true,World},&r);read.push_back(r);
                for(int a=0;a<39;a++)EACH(b,g.g[a]){
                    B z=(g.f[a]&bit(b)?g.g[b]^g.f[b]:g.f[b])&~bit(a);
                    if(z){tri.push_back(40*a+b);tri.push_back(z);}
                }
                W.push_back(tri);stepG(g,0,m);
                assert(has(g));readable.push_back(openC(g));
            }
            assert(key==string((char*)&g,sizeof g));
            int n=p%2?p:p/2,r=0;
            for(int i=0;i<n;i++)r+=readable[(2*i+t%2)%p];
            cout<<m<<','<<(m==6?14835:21529)<<','<<t<<','<<p<<','<<period(W)<<','<<period(readable)<<','<<accumulate(readable.begin(),readable.end(),0)<<','<<n<<","<<r<<","<<period(G)<<","<<period(F)<<","<<period(read)<<'\n';
            break;
        }
        stepG(g,0,m);
    }
 }
}
