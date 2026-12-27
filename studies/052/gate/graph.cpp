#include <cstring>
#include <type_traits>
#include "../policy.hpp"
constexpr int N=26;
static_assert(std::is_trivially_copyable<Graph>::value && sizeof(Graph)==2880);
extern "C" int graph_bytes(){return sizeof(Graph);}
extern "C" void advance(void *bytes,const char* policy,int sound0,int sound1,int speed0,int speed1,int* stats){
    Graph g; std::memcpy(&g,bytes,sizeof g);
    R in{};
    if(sound0>=0&&sound1>=0&&sound0!=sound1)in[sound0]=bit(sound1);
    if(speed0>=0&&speed1>=0&&speed0!=speed1)in[speed0]=bit(speed1);
    R oldC{},oldL{};
    for(int j=0;j<N;j++){
        oldC[j]=g.derived[j]&g.longer[j];
        oldL[j]=g.longer[j]&~g.derived[j];
    }
    if(std::strcmp(policy,"pin")==0)step47(g,N,in,"pin");
    else step52(g,N,in,policy);
    for(int j=0;j<8;j++)stats[j]=0;
    for(int u=0;u<N;u++){
        B C=g.derived[u]&g.longer[u],L=g.longer[u]&~g.derived[u];
        stats[0]+=__builtin_popcountll(oldC[u]&g.derived[u]&~g.longer[u]);
        stats[1]+=__builtin_popcountll(C&~oldC[u]);
        stats[2]+=__builtin_popcountll(g.g[u]);
        stats[3]+=__builtin_popcountll(g.f[u]);
        stats[4]+=__builtin_popcountll(C);
        stats[5]+=__builtin_popcountll(in[u]);
        stats[6]+=__builtin_popcountll(L);
        stats[7]+=__builtin_popcountll(oldC[u]&L);
    }
    std::memcpy(bytes,&g,sizeof g);
}
