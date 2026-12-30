#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "core.hpp"
#include "variant.hpp"
namespace old {
#include "../073/core.hpp"
}
static_assert(sizeof(old::Graph)==sizeof(Variant));
using Cues=std::initializer_list<int>;
void step(Variant& a,int rule,Cues cues){
 bool x[48]{};for(int i:cues)x[i]=true;
 a.tick(0,7,16,x,rule);
}
int main(){
 puts("off,nullSteps,firmReads,witnessDifference");
 for(int r:{6,5,3,8}){
  Variant a,b;
  for(auto g:{&a,&b}){
   g->e[0][7]=g->e[1][7]=g->e[2][7]=Graph::link;
   g->e[7][5]=Graph::firm;
  }
  int reads=0;
  for(int t=0;t<192;t++){
   Cues x{1,2},y{5},empty{};
   Cues c=t%3==0?x:t%3==1?y:empty;
   step(a,7,c);step(b,r,c);
   assert(!memcmp(&a,&b,sizeof a));
   for(int z=1;z<7;z++)assert(a.predict(0,7,16,z)==b.predict(0,7,16,z));
   reads+=a.predict(0,7,16,5);
  }
  assert(reads==64);
  if(r==6||r==8){step(a,7,{1});step(b,r,{1});if(r==8){step(a,7,{1,3});step(b,r,{1,3});}}
  else {step(a,7,{1,2});step(b,r,{1,2});}
  if(r==5||r==3){step(a,7,{2,5});step(b,r,{2,5});}
  else{step(a,7,{5});step(b,r,{5});}
  assert(memcmp(&a,&b,sizeof a));printf("%d,192,%d,1\n",r,reads);
 }
 Variant a;old::Graph b;
 unsigned v=37;
 for(int t=0;t<4096;t++){
  bool q[48]{};for(int x=1;x<11;x++){v=1664525u*v+1013904223u;q[x]=(v>>30)==0;}
  a.tick(0,11,20,q,0);b.tick(0,11,20,q);
  assert(!memcmp(&a,&b,sizeof a));
  for(int z=1;z<11;z++)assert(a.predict(0,11,20,z)==b.predict(0,11,20,z));
 }
}
