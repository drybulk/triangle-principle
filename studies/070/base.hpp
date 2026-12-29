#pragma once
#include "../061/audit.hpp"
#include "tmp/wide.hpp"
using G=wide::Graph;
using Rows=wide::R;
struct Packed{unsigned char edge[48][48]{},spare[576]{};};
static_assert(sizeof(Packed)==sizeof(Graph)&&sizeof(Graph)==2880);
inline Packed pack(const G&g){
 Packed p{};
 for(int u=0;u<48;u++)EACH(v,g.g[u]){
  auto k=bit(v);int t=g.life[u][v]&~(16|64);
  assert((g.longer[u]&k)?t==32:(t>0&&t<=8));
  p.edge[u][v]=(g.life[u][v]&16)|((g.life[u][v]&64)>>1)|(g.f[u]&k?128:0)|(g.derived[u]&k?64:0)|(g.longer[u]&k?9:t);
 }
 return p;
}
inline G unpack(const Packed&p){
 G g;
 for(int u=0;u<48;u++)for(int v=0;v<48;v++)if(int x=p.edge[u][v]){
   B k=bit(v);g.g[u]|=k;
   if(x&128)g.f[u]|=k;
   if(x&64)g.derived[u]|=k;
   if((x&15)==9)g.longer[u]|=k;
   g.life[u][v]=((x&15)==9?32:x&15)|(x&16)|((x&32)<<1);
 }
 return g;
}
inline B mask(int n){return bit(n)-1;}
inline B used(const G&g,int n){
 B z=0;for(int i=0;i<n;i++)if(g.g[i])z|=bit(i)|g.g[i];return z;
}
inline void attach(G&g,int u,int v){
 auto k=bit(v);
 if(!(g.g[u]&k)){g.g[u]|=k;g.derived[u]|=k;g.life[u][v]=4;}
 g.f[u]|=k;
}
inline Rows pulses(B x){Rows i{};i[0]=x;EACH(j,x)i[j]=1;return i;}
inline bool quiet66(const G&g,int a,int y){return g.g[a]&~g.f[a]&bit(y);}
inline B path(const G&g,int u,int y){
 B r=0;EACH(m,g.g[u])if((g.g[m]&bit(y))&&(!!(g.f[u]&bit(m))!=!!(g.f[m]&bit(y))))r|=bit(m);return r;
}
