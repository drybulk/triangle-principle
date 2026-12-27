#include <cstring>
#include <type_traits>
#include "../policy.hpp"
constexpr int N=26;
static_assert(std::is_trivially_copyable<Graph>::value);
extern "C" int graph_bytes(){return sizeof(Graph);}
extern "C" void advance(void *bytes,const char* policy,int sound0,int sound1,int speed0,int speed1,int* stats){
    Graph g; std::memcpy(&g,bytes,sizeof g);
    R in{};
    if(sound0>=0&&sound1>=0&&sound0!=sound1)in[sound0]=bit(sound1);
    if(speed0>=0&&speed1>=0&&speed0!=speed1)in[speed0]=bit(speed1);
    R old=g.longer;
    stats[0]=step47(g,N,in,policy);
    for(int k=1;k<6;k++)stats[k]=0;
    for(int u=0;u<N;u++){
        stats[1]+=__builtin_popcountll(g.longer[u]&~old[u]);
        stats[2]+=__builtin_popcountll(g.g[u]);
        stats[3]+=__builtin_popcountll(g.f[u]);
        stats[4]+=__builtin_popcountll(g.longer[u]);
        stats[5]+=__builtin_popcountll(in[u]);
    }
    std::memcpy(bytes,&g,sizeof g);
}
