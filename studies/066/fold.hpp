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
  auto k=bit(v);int t=g.life[u][v];
  assert((g.longer[u]&k)?t==32:(t>0&&t<=8));
  p.edge[u][v]=(g.f[u]&k?128:0)|(g.derived[u]&k?64:0)|(g.longer[u]&k?32:t);
 }
 return p;
}
inline G unpack(const Packed&p){
 G g;
 for(int u=0;u<48;u++)for(int v=0;v<48;v++)if(int x=p.edge[u][v]){
   B k=bit(v);g.g[u]|=k;
   if(x&128)g.f[u]|=k;
   if(x&64)g.derived[u]|=k;
   if(x&32)g.longer[u]|=k;
   g.life[u][v]=x&63;
 }
 return g;
}
struct Stats {long born=0,reuse=0,busy=0,multi=0,up=0,down=0,empty=0,peak=0;};
inline B mask(int n){return bit(n)-1;}
inline B used(const G&g,int n){
 B z=0;for(int i=0;i<n;i++)if(g.g[i])z|=bit(i)|g.g[i];return z;
}
inline void attach(G&g,int u,int v){
 auto k=bit(v);
 if(!(g.g[u]&k)){g.g[u]|=k;g.derived[u]|=k;g.life[u][v]=4;}
 g.f[u]|=k;
}
// kind 1: two incident input edges, kind 2: also one active observed neighbour.
struct Core{
 int ext,mode,kind;const string&law;
 wide::Delta50 tick(G&g,const Rows&i,Stats*st=nullptr)const{
  B inner=mask(48)^mask(ext);
  Rows now{},old{};
  B touched=0;
  for(int u=0;u<ext;u++){
    EACH(v,i[u]){assert(v<ext);now[u]|=bit(v);now[v]|=bit(u);touched|=bit(u)|bit(v);}
    if(kind==2)EACH(v,g.f[u]&~g.derived[u]&mask(ext)){old[u]|=bit(v);old[v]|=bit(u);}
  }
  auto d=wide::step60(g,48,i,law,mode);
  if(!kind)return d;
  B occupied=used(g,48)&inner,free=inner&~occupied;
  if(st)EACH(m,inner){st->up+=pc(d.promote[m]);st->down+=pc(d.demote[m]);}
  // All matches come from one snapshot. A new identity has to be entirely isolated.
  G snap=g;
  EACH(h,touched){
    B group=now[h]|old[h];
    EACH(u,group)EACH(v,group&~mask(u+1)){
      if(!(now[h]&(bit(u)|bit(v))))continue;
      B common=snap.g[u]&snap.g[v]&snap.g[h]&inner,match=0;
      EACH(m,common)if(snap.g[m]&bit(h))match|=bit(m);
      if(!match){
        if(!free){if(st)st->busy++;continue;}
        match=free&-free;free^=match;if(st)st->born++;
      }else if(st){st->reuse++;st->multi+=pc(match)>1;}
      EACH(m,match){attach(g,u,m);attach(g,v,m);attach(g,h,m);attach(g,m,h);}
    }
  }
  if(st)st->peak=max(st->peak,long(pc(inner&~free)));
  return d;
 }
};
inline Rows pulses(B x){Rows i{};i[0]=x;EACH(j,x)i[j]=1;return i;}
inline bool quiet66(const G&g,int a,int y){return g.g[a]&~g.f[a]&bit(y);}
inline B path(const G&g,int u,int y){
 B r=0;EACH(m,g.g[u])if((g.g[m]&bit(y))&&(!!(g.f[u]&bit(m))!=!!(g.f[m]&bit(y))))r|=bit(m);return r;
}
// Two 10 triangles must share their second premise.
inline B join66(const G&g,int s,int a,int y,B pool){
 B piv=0;EACH(m,g.f[s]&g.f[a]&pool)if(quiet66(g,m,y))piv|=bit(m);return piv;
}
