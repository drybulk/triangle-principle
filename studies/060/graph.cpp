#include <cassert>
#include "policy.hpp"
#include <cstring>
static_assert(sizeof(Graph)==2880);
constexpr int N=39;
int count(R r){int s=0;for(auto v:r)s+=__builtin_popcountll(v);return s;}
extern "C" void decide(void *buf,const char *name,B input,int tie,int mode,int* out,int force){
 Graph g;memcpy(&g,buf,sizeof g);
 std::string arm(name);
 auto step=[&](Graph&h,B x,bool commit){
   R i{};i[0]=x;EACH(k,x)i[k]=1;
   auto prior=h;
   auto d=step60(h,N,i,arm,mode);
   if(commit){
      for(int a=1;a<=4;a++){
        if(d.promote[a]&32)out[11]|=1<<(a-1);
        if(d.demote[a]&32)out[12]|=1<<(a-1);
      }
      out[4]+=count(d.promote);out[5]+=count(d.demote);
      for(int u=0;u<N;u++)out[6]+=__builtin_popcountll(prior.longer[u]&prior.derived[u]&h.longer[u]&~h.derived[u]);
   }
 };
 out[13]=!!(g.g[4]&32);out[14]=!!(g.f[4]&32);out[15]=!!(g.f[0]&16);
 step(g,input,true);
 out[16]=!!(g.longer[4]&32);out[17]=!!(g.f[4]&32);out[18]=!!(g.g[4]&32);
 auto prior=g;
 int best=-2,k=0;B priority=0;for(int a=1;a<=4;a++)priority|=g.longer[a]&g.g[a]&~g.f[a]&96;
 for(int j=0;j<4;j++){
   int a=(tie+j)%4+1;
   // Hypothetical active first premise before advancing the graph.
   B p=(g.g[a]&~g.f[a]&(priority?g.longer[a]:~B(0)))>>5&3;
   int score=int(p&1)-int(p>>1);
   out[1]|=int(p&1)<<(a-1);out[2]|=int(p>>1)<<(a-1);
   if(score>best){best=score;k=a;out[3]=1;}
   else if(score==best)out[3]++;
 }
 if(out[16]&&!out[17]){
   B top=0;int best0=-3;
   prior.g[4]&=~B(32);
   for(int a=1;a<=4;a++)top|=prior.g[a]&~prior.f[a]&prior.longer[a]&96;
   for(int j=0;j<4;j++){
    int a=(tie+j)%4+1;
    B v=prior.g[a]&~prior.f[a]&(top?prior.longer[a]:~B(0));
    int s=bool(v&32)-int(bool(v&64));
    if(s>best0){best0=s;out[19]=a;}
   }
 }
 bool old=!!(g.g[4]&32);
 if(force>=0)k=force;step(g,k?bit(k):0,true);
 out[20]=old;out[0]=k;out[7]=count(g.g);out[8]=count(g.f);
 for(int u=0;u<N;u++){out[9]+=__builtin_popcountll(g.derived[u]&g.longer[u]);out[10]+=__builtin_popcountll(g.longer[u]&~g.derived[u]);}
 memcpy(buf,&g,sizeof g);
}
