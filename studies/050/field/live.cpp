#include <bits/stdc++.h>
#include "../policy.hpp"
extern "C" {
const char* arm="sole";
void select_policy(int j){const char* names[]={"sole","cue","absent","miss"};arm=names[j];}
Graph* init(){return new Graph{};}
void destroy(Graph*g){delete g;}
void tick(Graph*g,int on,int off){
 R i{};i[0]=on; EACH(j,off)i[j]=1;
 step50(*g,29,i,arm);
}
int probe(Graph*g,int u){
 Graph h=*g; tick(&h,1<<u,0);
 return h.infer({29,8,4,true,World})[0]&~7ULL;
}
}
