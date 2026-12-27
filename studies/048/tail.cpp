#define RAW_LIB
#include "raw.cpp"
string key(const Graph&g){
    string s;
    for(int u=0;u<7;u++){
        for(B b:{g.g[u],g.f[u],g.longer[u],g.derived[u]})s+=char(b);
        for(int j=0;j<7;j++)s+=char(g.life[u][j]);
    }
    return s;
}
int main(){
    cout<<"arm,noise,lag,interval,laps,order,start,period,anyG,Gpair,Wpair,Ppair,inducedPair,deltaPair,newActionEdges,Wperiod\n";
    for(auto arm:policies)for(int lag:{0,1,2})for(string noise:{"none","locked","early"})
    for(int gap:{5,9,17})for(int laps:{1,4}){
        array<int,4> o={0,1,2,3};
        do{
            Tape t((4*laps-1)*gap+lag+2);
            for(int j=0;j<4*laps;j++)scene(t,j*gap,o[j%4]/2,o[j%4]%2,lag,noise);
            Trace r;B prev=0;
            for(auto v:t){r.tick(edges(prev,v,false),arm);prev=v;}
            unordered_map<string,int> seen;
            for(int w=0;;w++){
                if(w>200000)throw runtime_error("no cycle");
                auto [it,add]=seen.emplace(key(r.g),w);
                if(!add){
                    vector<string> events;int p=w-it->second,any=0,G=0,W=0,P=0,A=0,D=0,nb=r.birth;
                    for(int j=0;j<p;j++){
                        string ws;
                        for(int a=0;a<7;a++)EACH(b,r.g.g[a])EACH(c,r.g.g[b]&~bit(a))
                            if(bool(r.g.f[a]&bit(b))!=bool(r.g.f[b]&bit(c))){
                                ws+=char(a);ws+=char(b);ws+=char(c);
                            }
                        events.push_back(ws);
                        Trial u=probe(r.g,arm,1),v=probe(r.g,arm,2);
                        auto match=[](B first,B second){return first==bit(3)&&second==bit(4);};
                        any+=!!(u.stored|v.stored);
                        G+=match(u.stored,v.stored);W+=match(u.via,v.via);
                        P+=match(u.output,v.output);A+=match(u.induced,v.induced);
                        D+=match(u.output&~v.output,v.output&~u.output);
                        r.tick({},arm);
                    }
                    int wp=1;
                    for(;wp<p;wp++){
                        if(p%wp)continue;
                        bool match=true;
                        for(int j=0;j<p;j++)if(events[j]!=events[j%wp])match=false;
                        if(match)break;
                    }
                    assert(key(r.g)==it->first);
                    cout<<arm<<','<<noise<<','<<lag<<','<<gap<<','<<laps<<",s";for(int v:o)cout<<v;
                    for(int v:{it->second,p,any,G,W,P,A,D,r.birth-nb,wp})cout<<','<<v;
                    cout<<'\n';break;
                }
                r.tick({},arm);
            }
        }while(next_permutation(o.begin(),o.end()));
    }
}
