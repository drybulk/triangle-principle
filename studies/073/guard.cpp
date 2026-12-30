#include "core.hpp"
#include <cstdio>
#include <cassert>
#include <cstring>
#include <initializer_list>
void tick(Graph&g,int off,std::initializer_list<int> xs){
 bool now[48]{};for(int x:xs)now[x]=true;
 g.tick(0,6,15,now,off!=1,off!=2,off!=3);
}
int main(){
 puts("off,nullSteps,positiveReads,eventDifferences");
 for(int off:{1,2,3}){
  Graph a,b;int pos=0;
  for(int t=0;t<128;t++){
   tick(a,0,{1+t%2});tick(b,off,{1+t%2});
   assert(!memcmp(&a,&b,sizeof a));
   for(int z=1;z<6;z++){assert(a.predict(0,6,15,z)==b.predict(0,6,15,z));pos+=a.predict(0,6,15,z);}
  }
  a=b=Graph{};
  auto step=[&](std::initializer_list<int> x){tick(a,0,x);tick(b,off,x);};
  step({1});step({2});
  if(off==2){step({1,3});step({2});assert(!a.e[3][2]&&b.e[3][2]);}
  else{step({1});step({});if(off==1)assert(a.e[1][2]==Graph::rejected&&!b.e[1][2]);
   else{step({1});step({2});step({1});assert(a.predict(0,6,15,2)&&!b.predict(0,6,15,2));}}
  assert(memcmp(&a,&b,sizeof a));printf("%d,128,%d,1\n",off,pos);
 }
}
