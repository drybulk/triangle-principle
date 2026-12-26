#define LIBRARY
#include "delay.cpp"
// t>=44, only five nodes and derived edges can remain.
string key(const Graph& g){
    string s;
    assert(g.longer==R{} && g.derived==g.g);
    for(int i=0;i<5;i++){
        s+=char(g.f[i]);
        for(int j=0;j<5;j++)s+=char(g.life[i][j]);
    }
    return s;
}
int main(){
    cout<<"seed,start,period,left,right,distinct,correct,opposite,margin,peak,Wperiod\n";
    Law l{5,8,4,true,World};
    for(int seed=0;seed<512;seed++){
        Tape tape=noise(seed,"burst");
        Graph g[2];map<string,int> seen;
        vector<array<int,4>> hist; vector<string> ws;
        for(int t=-3;t<200000;t++){
            R i{};
            if(t==-3)i[b]=mask;
            if(t==-2)i[a]=bit(b);
            if(t>=1&&t<=12)i=tape[t];
            for(int h:{0,1}){
                if(!t)i[a]=bit(x+h);
                g[h].write(l,g[h].infer(l),i);
            }
            if(t<44)continue;
            auto k=key(g[0])+key(g[1]);
            if(seen.count(k)){
                int j=seen[k],diff=0,win=0,lose=0,margin=0,mx=0;
                for(int s=j;s<t;s++){
                    auto [u,v,n,m]=hist[s-44];
                    diff+=u!=v;win+=u==1&&v==2;lose+=u==2&&v==1;
                    margin+=(u==1)-(u==2)+(v==2)-(v==1);mx=max({mx,n,m});
                }
                auto last=hist[j-44];
                cout<<seed<<','<<j<<','<<t-j<<','<<last[2]<<','<<last[3]<<','<<diff<<','<<win<<','<<lose<<','<<margin<<','<<mx;
                int p=1;
                for(;p<=t-j;p++){
                    if((t-j)%p)continue;
                    bool ok=true;
                    for(int u=j;u<t;u++)if(ws[u-44]!=ws[j+(u-j)%p-44])ok=false;
                    if(ok)break;
                }
                cout<<','<<p<<'\n';
                break;
            }
            seen[k]=t;
            string w;
            for(int h:{0,1})for(int u=0;u<5;u++)EACH(v,g[h].g[u])
                EACH(c,g[h].g[v]&~bit(u))
                    if(bool(g[h].f[u]&bit(v))!=bool(g[h].f[v]&bit(c)))
                        w+=char(h*125+25*u+5*v+c);
            ws.push_back(w);
            // q->a arrives at t. With no incoming q, it cannot change core edges.
            auto read=[](const Graph& h){return int((h.g[a]&~h.f[a]&mask)>>x);};
            hist.push_back({read(g[0]),read(g[1]),sizeG(g[0].g),sizeG(g[1].g)});
            if(t==126)for(int h:{0,1})assert(hist.back()[h]==int(run({"world",World},"paths",tape,128,x+h).pred>>x));
        }
    }
}
