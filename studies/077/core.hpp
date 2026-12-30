#pragma once
#include <cstdint>
struct Graph {
 enum State : uint8_t {none,link,rejected,trial,firm};
 State e[48][48]{};
 bool fires(int h,int n,int m)const{
  if(!e[h][m])return false;
  for(int x=0;x<n;x++)if(x!=h&&e[x][m]&&!e[h][x])return false;
  return true;
 }
 bool predict(int h,int n,int L,int z,int cut=-1)const{
  for(int x=0;x<n;x++)if(x!=h&&x!=cut&&e[h][x]&&e[x][z]==link)return true;
  for(int m=n;m<L;m++)if(m!=cut&&e[m][z]&&fires(h,n,m))return true;
  return false;
 }
 void clear(int m){for(int i=0;i<48;i++)e[i][m]=e[m][i]=none;}
 struct Null {void operator()(int,int,int,bool,int)const{}};
 template<class Observe=Null> void tick(int h,int n,int L,const bool now[],bool cross,bool first,bool contrast,bool fold=true,int policy=0,Observe record={}){
  auto propose=[&](int z,int parent,bool marked){
   auto wants=[&](int x){return x!=h&&x!=z&&(marked?e[x][parent]==firm:e[h][x]&&(parent<0||e[x][parent]));};
   int slot=-1;
   for(int m=n;m<L;m++){
    if(!e[h][m]&&slot<0)slot=m;
    if(e[m][z]){bool same=true;for(int x=0;x<n;x++)if(x!=h&&bool(e[x][m])!=wants(x))same=false;
     if(same){record(z,parent,m,marked,0);return;}}
   }
   int width=0;for(int x=0;x<n;x++)width+=wants(x);
   if(!width)return;
   record(z,parent,slot,marked,slot<0?-1:1);
   if(slot>=0)for(int x=0;x<n;x++)if(wants(x)){e[x][slot]=e[h][slot]=link;e[slot][z]=trial;}
  };
  bool old[48]{},wrong[48]{};
  for(int z=0;z<n;z++)if(z!=h)wrong[z]=now[z]&&!predict(h,n,L,z);
  for(int m=n;m<L;m++)old[m]=e[h][m];
  // Decide on the pre-write graph. Only policy 3 requires quiet supersets.
  auto wider=[&](int c,int p){
   bool strict=false;
   for(int x=0;x<n;x++)if(x!=h){
    if(e[x][c]&&!e[x][p])return false;
    if(!e[x][c]&&e[x][p])strict=true;
   }
   return strict;
  };
  bool ready[48]{};
  for(int c=n;c<L;c++)if(fires(h,n,c))for(int z=0;z<n;z++)if(now[z]&&e[c][z]==(policy>=2?firm:trial)){
   ready[c]=true;
   if(policy==3)for(int p=n;p<L;p++)if(e[p][z]&&wider(c,p)&&fires(h,n,p))ready[c]=false;
   if(policy&&ready[c])for(int p=n;p<L;p++)if(old[p]&&e[p][z]&&wider(c,p)){
    old[p]=false;record(z,c,p,false,2);
   }
  }
  for(int p=n;p<L;p++)if(!old[p]&&e[h][p])clear(p);
  for(int m=n;m<L;m++)if(old[m])for(int z=0;z<n;z++)if(e[m][z]){
   int k=0,last=-1,miss=0,lost=-1;
   for(int x=0;x<n;x++)if(x!=h&&e[x][m]){last=x;k++;if(!e[h][x]){miss++;lost=x;}}
   if(!miss){
    if(!now[z])clear(m);
    else if(fold&&k==1&&ready[m]){e[last][z]=link;clear(m);}
    else e[m][z]=firm;
   }else if(contrast&&!now[z]&&miss==1&&e[lost][m]!=firm){
    e[lost][m]=firm;propose(z,m,true);
   }
  }
  for(int z=0;z<n;z++)if(z!=h){
   for(int x=0;x<n;x++)if(x!=h&&x!=z&&e[h][x]){
    auto &v=e[x][z];if(!now[z]&&v==link)v=rejected;
    if(wrong[z]&&v==none)v=link;
   }
   if(!wrong[z]||predict(h,n,L,z))continue;
   if(!first)propose(z,-1,false);
   if(cross)for(int m=n;m<L;m++)if(old[m]&&e[m][z])propose(z,m,false);
   if(first)propose(z,-1,false);
  }
  for(int x=0;x<n;x++)if(x!=h)e[h][x]=e[x][h]=now[x]?link:none;
 }
};
static_assert(sizeof(Graph)==2304);
