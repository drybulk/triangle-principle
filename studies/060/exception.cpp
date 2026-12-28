#include "policy.hpp"
#include <cassert>
// Transition-level test, not a reachable-state or success claim.
// 7->1 is active. 1->5 and 2->5 are dormant C.
int main(){
 Graph g;
 g.f[7]=g.g[7]=bit(1);g.life[7][1]=8;
 for(int a:{1,2}){g.g[a]=g.longer[a]=g.derived[a]=bit(5);g.life[a][5]=32;}
 for(int mode:{0,5,6,7})for(bool miss:{false,true})for(int s:{7,8}){
  Graph h=g;R i{};i[0]=bit(s);i[s]=1;
  auto d=step60(h,39,i,miss?"missConfirm":"absentConfirm",mode);
  assert(bool(d.demote[1]&32)==(s==7&&miss));
  int votes=0;
  for(int a:{1,2})if(h.g[a]&~h.f[a]&h.longer[a]&32)votes|=bit(a-1);
  assert(votes==(s==7&&miss?2:3));
 }
}
