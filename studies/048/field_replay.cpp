#include <bits/stdc++.h>
#include "../047/policy.hpp"
using namespace std;
// Observed changes in speed and hearing are independent one-tick pulses.
// No information about speaker, cause, movement or seed enters a sensory symbol.
constexpr int n=29;
int main(){
    ifstream f("field/readings.csv");string line;getline(f,line);
    ofstream o("field_graph.csv");
    o<<"seed,move,other,arm,t,vs,hs,velocityG,soundG,velocityW,soundW,senseEdges,velocityP,soundP,muteVelocityG\n";
    while(getline(f,line)){
        array<int,9> V,H;int seed,move,other,k;double speed;int hear;
        for(int t=0;t<=8;t++){
            if(t)assert(getline(f,line));
            replace(line.begin(),line.end(),',',' ');
            istringstream s(line);
            s>>seed>>move>>other>>k>>speed>>hear>>V[t]>>H[t];assert(s&&k==t);
        }
        B vel=V[1]!=V[0]?bit(3+V[1]):0,snd=H[1]!=H[0]?bit(12+H[1]):0;
        int u=move<0?1:2;
        for(string arm:{"world","pin","active","ttl128"}){
            Graph g,mute;
            for(int t=0;t<=137;t++){
                R i{};if(!t)i[0]=bit(u);
                if(t==1)i[u]=1;
                for(int j=1;j<=8;j++){
                    B events=(V[j]!=V[j-1]?bit(3+V[j]):0)|(H[j]!=H[j-1]?bit(12+H[j]):0);
                    if(t==j)i[0]|=events;
                    if(t==j+1){EACH(b,events)i[b]=1;}
                }
                step47(g,n,i,arm);
                R m=i;
                m[0]&=bit(12)-1;
                for(int j=12;j<n;j++)m[j]=0;
                step47(mute,n,m,arm);
                Graph h=g;R cue{};cue[0]=bit(u);step47(h,n,cue,arm);
                auto w=h.g[u]&~h.f[u],p=h.infer({n,8,4,true,World})[0];
                if(t<=10||t==25||t==137)
                    o<<seed<<','<<move<<','<<other<<','<<arm<<','<<t<<','<<!!vel<<','<<!!snd<<','<<!!(vel&g.g[u])<<','<<!!(snd&g.g[u])<<','<<!!(vel&w)<<','<<!!(snd&w)<<','<<__builtin_popcountll(g.g[u]&~B(7))<<','<<!!(vel&p)<<','<<!!(snd&p)<<','<<!!(vel&mute.g[u])<<'\n';
            }
        }
    }
}
