#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
namespace original {
#include "../076/core.hpp"
#include "../076/variant.hpp"
}
using namespace std;
static_assert(sizeof(Variant)==2304&&sizeof(original::Variant)==sizeof(Variant));
using Set=initializer_list<int>;
void tick(Variant& g,int r,Set in){
 bool q[48]{};for(int x:in)q[x]=true;g.tick(0,7,16,q,r);
}
void equal(const Variant&a,const Variant&b){
 assert(!memcmp(&a,&b,sizeof a));
 for(int z=1;z<7;z++)assert(a.predict(0,7,16,z)==b.predict(0,7,16,z));
}
int main(){
 puts("rule,bytes,rollbackBoth,nullSteps,positiveReads,firstPreserved,qualifiedRecovered,rejectedRestored,refuted");
 for(int k:{3,4}){
  for(int r:{k,10+k}){
   Variant a;original::Variant b;unsigned v=37;
   for(int t=0;t<4096;t++){
    bool q[48]{};for(int x=1;x<11;x++){v=1664525u*v+1013904223u;q[x]=(v>>30)==0;}
    a.tick(0,11,20,q,r);b.tick(0,11,20,q,r);
    assert(!memcmp(&a,&b,sizeof a));
    for(int z=1;z<11;z++)assert(a.predict(0,11,20,z)==b.predict(0,11,20,z));
   }
  }
  Variant g;
  g.e[0][7]=g.e[1][7]=g.e[2][7]=Graph::link;g.e[7][5]=Graph::firm;
  Variant a=g,b=g,c=g;int reads=0;
  for(int t=0;t<192;t++){
   Set x{1,2},y{5},empty{};
   auto q=t%3==0?x:t%3==1?y:empty;
   tick(g,k,q);tick(a,10+k,q);tick(b,20+k,q);tick(c,30+k,q);
   equal(g,a);equal(g,b);equal(g,c);reads+=g.predict(0,7,16,5);
  }
  assert(reads==64);
  for(int r:{k+20,k+30}){
   for(bool single:{false,true}){
    Variant u=g;
    u.e[3][7]=Graph::link;u.e[0][8]=u.e[1][8]=Graph::link;
    u.e[8][5]=Graph::trial;u.e[1][5]=Graph::rejected;
    if(!single)u.e[2][8]=Graph::link;
    tick(u,r,{1,2,3});tick(u,r,{5});
    assert(u.e[7][5]==Graph::firm&&u.e[8][5]==Graph::firm&&u.e[1][5]==Graph::rejected);
    Variant neg=u;
    tick(neg,r,{});tick(neg,r,{1,2});tick(neg,r,{});
    assert(!neg.e[8][5]&&neg.e[7][5]==Graph::firm);
    tick(u,r,{});tick(u,r,{1,2,3});tick(u,r,{5});
    if(r>=30){
     assert(u.e[7][5]==Graph::firm&&u.e[8][5]==Graph::firm);
     tick(u,r,{});tick(u,r,{1,2});tick(u,r,{5});
    }
    assert(!u.e[7][5]);
    assert(single?u.e[1][5]==Graph::link:u.e[8][5]==Graph::firm);
   }
   Variant v;v.e[1][5]=Graph::rejected;
   for(int i=0;i<3;i++){
    tick(v,r,{1});tick(v,r,{5});
    if(!i)assert(v.e[7][5]==Graph::trial);
    if(i==1)assert(v.e[7][5]==Graph::firm&&v.e[1][5]==Graph::rejected);
   }
   assert(v.e[1][5]==Graph::link);
   printf("%d,%zu,8192,192,%d,1,1,1,1\n",r,sizeof v,reads);
  }
 }
}
