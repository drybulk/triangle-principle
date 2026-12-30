#pragma once
#include <cstdint>
struct Graph {
 enum State : uint8_t {none, link, rejected, trial, firm};
 State e[48][48]{};
 // h is the external junction. Other external nodes are anonymous.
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
 void clear(int m){
  for(int i=0;i<48;i++)e[i][m]=e[m][i]=none;
 }
 void tick(int h,int n,int limit,const bool now[],bool keep=true,bool residual=true,bool meet=true){
  bool wrong[48]{};
  for(int z=0;z<n;z++)if(z!=h)wrong[z]=now[z]&&!predict(h,n,limit,z);
  for(int m=n;m<limit;m++)if(fires(h,n,m))
   for(int z=0;z<n;z++)if(e[m][z]){
    if(now[z])e[m][z]=firm;else clear(m);
   }
  for(int z=0;z<n;z++)if(z!=h){
   bool supported=false;
   for(int x=0;x<n;x++)if(x!=h&&x!=z&&e[h][x]){
    auto &v=e[x][z];
    if(!now[z]&&v==link)v=keep?rejected:none;
    if(now[z]&&v==none&&(!residual||wrong[z]))v=link;
    supported|=v==link;
   }
   if(!meet||!wrong[z]||supported)continue;
   int m=n;while(m<limit&&e[h][m])m++;
   if(m==limit)continue;
   for(int x=0;x<n;x++)if(x!=h&&x!=z&&e[h][x])e[x][m]=link;
   for(int x=0;x<n;x++)if(e[x][m]){e[h][m]=link;e[m][z]=trial;break;}
  }
  for(int x=0;x<n;x++)if(x!=h)e[h][x]=e[x][h]=now[x]?link:none;
 }
};
static_assert(sizeof(Graph)==2304);
