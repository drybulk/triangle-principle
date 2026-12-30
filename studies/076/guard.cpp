#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
namespace original {
#include "../075/core.hpp"
#include "../075/variant.hpp"
}
using namespace std;
static_assert(sizeof(original::Variant)==sizeof(Variant));
using Set=initializer_list<int>;
void tick(Variant& g,int r,Set in){
 bool q[48]{};for(int x:in)q[x]=true;g.tick(0,7,16,q,r);
}
void equal(const Variant&a,const Variant&b){
 assert(!memcmp(&a,&b,sizeof a));
 for(int z=1;z<7;z++)assert(a.predict(0,7,16,z)==b.predict(0,7,16,z));
}
int main(){
 puts("rule,rollback,nullSteps,reads,firmTest,foldTest");
 for(int r:{3,4}){
  Variant a;original::Variant b;unsigned v=37;
  for(int t=0;t<4096;t++){
   bool q[48]{};for(int x=1;x<11;x++){v=1664525u*v+1013904223u;q[x]=(v>>30)==0;}
   a.tick(0,11,20,q,r);b.tick(0,11,20,q,r);
   assert(!memcmp(&a,&b,sizeof a));
   for(int z=1;z<11;z++)assert(a.predict(0,11,20,z)==b.predict(0,11,20,z));
  }
  Variant g;
  g.e[0][7]=g.e[1][7]=g.e[2][7]=g.e[3][7]=Graph::link;g.e[7][5]=Graph::firm;
  g.e[0][8]=g.e[1][8]=g.e[2][8]=Graph::link;g.e[8][5]=Graph::firm;
  Variant h=g;int reads=0;
  for(int t=0;t<192;t++){
   Set x{1,2,3},y{5},empty{};
   auto c=t%3==0?x:t%3==1?y:empty;
   tick(g,r,c);tick(h,r+10,c);equal(g,h);reads+=h.predict(0,7,16,5);
  }
  assert(reads==64&&h.e[7][5]==Graph::firm);
  for(bool fold:{false,true}){
   Variant u=g;u.e[8][5]=Graph::trial;
   if(fold)u.e[2][8]=Graph::none;
   u.e[0][9]=u.e[1][9]=u.e[2][9]=u.e[3][9]=Graph::link;u.e[9][6]=Graph::firm;
   Variant v=u;
   tick(u,r,{1,2});tick(v,r+10,{1,2});equal(u,v);
   assert(v.e[7][5]==Graph::firm);
   tick(u,r,{5});tick(v,r+10,{5});
   assert(u.e[7][5]==Graph::firm&&!v.e[7][5]&&v.e[9][6]==Graph::firm);
   assert(fold?v.e[1][5]==Graph::link:v.e[8][5]==Graph::firm);
   assert(memcmp(&u,&v,sizeof u));
  }
  printf("%d,4096,192,%d,1,1\n",r,reads);
 }
}
