#pragma once
#include <cstdint>
struct Graph {
 enum State : uint8_t {none, link, rejected, trial, firm};
 State e[48][48]{};
 bool fires(int h,int n,int m) const {
  if(!e[h][m])return false;
  for(int x=0;x<n;x++)if(x!=h&&e[x][m]&&!e[h][x])return false;
  return true;
 }
 bool predict(int h,int n,int limit,int z,int cut=-1) const {
  for(int x=0;x<n;x++)if(x!=h&&x!=cut&&e[h][x]&&e[x][z]==link)return true;
  for(int m=n;m<limit;m++)if(m!=cut&&e[m][z]&&fires(h,n,m))return true;
  return false;
 }
 void clear(int m){for(int i=0;i<48;i++)e[i][m]=e[m][i]=none;}
 void tick(int h,int n,int limit,const bool now[],bool subset,bool release,bool fold,bool guard=true){
  bool wrong[48]{};
  for(int z=0;z<n;z++)if(z!=h)wrong[z]=now[z]&&!predict(h,n,limit,z);
  for(int m=n;m<limit;m++)if(e[h][m])
   for(int z=0;z<n;z++)if(e[m][z]){
    bool hit=fires(h,n,m);
    if(!now[z]){if(hit)clear(m);continue;}
    if(!hit){
     if(!wrong[z]||!subset)continue;
     bool fits=true;for(int x=0;x<n;x++)if(x!=h&&x!=z&&e[h][x]&&!e[x][m])fits=false;
     if(guard&&!fits)continue;
    }
    int last=-1,k=0;
    for(int x=0;x<n;x++)if(x!=h&&e[x][m]){
     if(!e[h][x]||(release&&now[x]))e[x][m]=none;
     else {last=x;k++;}
    }
    if(!k)clear(m);
    else if(fold&&hit&&k==1){e[last][z]=link;clear(m);}
    else e[m][z]=hit?firm:trial;
   }
  for(int z=0;z<n;z++)if(z!=h){
   for(int x=0;x<n;x++)if(x!=h&&x!=z&&e[h][x]){
    auto &v=e[x][z];
    if(!now[z]&&v==link)v=rejected;
    if(wrong[z]&&v==none)v=link;
   }
   if(!wrong[z]||predict(h,n,limit,z))continue;
   int m=n;while(m<limit&&e[h][m])m++;
   if(m==limit)continue;
   for(int x=0;x<n;x++)if(x!=h&&x!=z&&e[h][x]){e[x][m]=e[h][m]=link;e[m][z]=trial;}
  }
  for(int x=0;x<n;x++)if(x!=h)e[h][x]=e[x][h]=now[x]?link:none;
 }
};
static_assert(sizeof(Graph)==2304);
