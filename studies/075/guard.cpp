#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
namespace prior {
#include "../074/core.hpp"
}
using namespace std;
static_assert(sizeof(prior::Graph)==sizeof(Variant));
using Set=initializer_list<int>;
void tick(Variant& g,Set in,int r){
 bool a[48]{};for(int x:in)a[x]=true;g.tick(0,11,20,a,r);
}
int main(){
 puts("rule,nullSteps,positiveReads,activeDifference");
 for(int r:{1,2,3,4,5}){
  Variant a,b;
  for(auto g:{&a,&b}){
   g->e[0][11]=g->e[1][11]=g->e[3][11]=Graph::link;
   g->e[11][5]=Graph::firm;
  }
  int reads=0;
  for(int t=0;t<192;t++){
   Set x{1,3},y{5},empty{};
   auto c=t%3==0?x:t%3==1?y:empty;
   tick(a,c,0);tick(b,c,r);assert(!memcmp(&a,&b,sizeof a));
   for(int z=1;z<11;z++)assert(a.predict(0,11,20,z)==b.predict(0,11,20,z));
   reads+=a.predict(0,11,20,5);
  }
  assert(reads==64);
  if(r>=3){tick(a,{1},0);tick(b,{1},r);tick(a,{},0);tick(b,{},r);}
  else{
   a.e[1][5]=b.e[1][5]=a.e[8][5]=b.e[8][5]=Graph::rejected;
   tick(a,{1,8},0);tick(b,{1,8},r);tick(a,{5},0);tick(b,{5},r);
  }
  assert(memcmp(&a,&b,sizeof a));printf("%d,192,%d,1\n",r,reads);
 }
 Variant a;prior::Graph b;unsigned v=37;
 for(int t=0;t<4096;t++){
  bool q[48]{};for(int x=1;x<11;x++){v=1664525u*v+1013904223u;q[x]=(v>>30)==0;}
  a.tick(0,11,20,q,0);b.tick(0,11,20,q,false,false,true);
  assert(!memcmp(&a,&b,sizeof a));
  for(int z=1;z<11;z++)assert(a.predict(0,11,20,z)==b.predict(0,11,20,z));
 }
 // Given an intact firm parent and already refuted single links.
 for(int r:{1,2}){
  Variant p;
  p.e[0][11]=p.e[1][11]=p.e[3][11]=p.e[8][11]=Graph::link;p.e[11][5]=Graph::firm;
  for(int x:{1,2,3,4,8,9})p.e[x][5]=Graph::rejected;
  auto child=[&](Variant& g,Set in){
   tick(g,in,r);tick(g,{5},r);tick(g,{},r);
   assert(g.e[11][5]==Graph::firm);
   return r==1?13:12;
  };
  Variant f=p,t=p;
  int m=child(f,{2,4,8});assert(f.e[m][5]==Graph::trial&&f.e[8][m]);
  tick(f,{1,4,8},r);assert(f.predict(0,11,20,5)&&!f.predict(0,11,20,5,m));
  tick(f,{},r);assert(!f.e[0][m]&&f.e[11][5]==Graph::firm);
  m=child(t,{1,3,9});tick(t,{1,3},r);
  assert(t.predict(0,11,20,5)&&!t.predict(0,11,20,5,m));
  tick(t,{5},r);assert(t.e[m][5]==Graph::firm&&t.e[11][5]==Graph::firm);
 }
}
