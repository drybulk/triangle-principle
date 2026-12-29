#pragma once
#include "base.hpp"
// No reserved symbol in the kernel. The port count is provided by the world.
struct Count{int recruit=0,fire=0,learn=0,up=0,down=0,readC=0;};
struct Kernel{
 int n,mode;
 const string &law;
 Rows predict(const G&g,Rows*multiple=nullptr,Count*cnt=nullptr)const{
  Rows p{}; B ext=mask(n);
  for(int h=0;h<n;h++)EACH(b,g.g[h]){
   bool active=g.f[h]&bit(b);
   // External paths keep XOR. Across the boundary only 10 may exit.
   B v=(active?g.g[b]^g.f[b]:(b<n?g.f[b]:0))&ext&~bit(h);
   if(multiple)(*multiple)[h]|=p[h]&v;
   if(cnt&&b>=n)cnt->readC+=pc(v&g.longer[b]);
   p[h]|=v;
  }
  return p;
 }
 void tick(G&g,const Rows&i,bool enable,Count&c)const{
  if(!enable){wide::step60(g,48,i,law,mode);return;}
  B ext=mask(n),pool=mask(48)^ext,dst=0;
  Rows multi{},p=predict(g,&multi,&c),up{},down{};
  auto before=g.g,derived=g.derived,oldLong=g.longer;
  for(int h=0;h<n;h++)if(i[h]){
   dst|=i[h];
   EACH(b,g.g[h]){
    B obs=i[h]&~bit(h),quiet=~g.f[b]&~bit(h);
    if(g.f[h]&bit(b)){
     up[b]|=obs&~multi[h]&quiet&derived[b]&~oldLong[b];
     if(law=="missConfirm")down[b]|=quiet&oldLong[b]&~obs;
     // Common-source induction. Only new writes, no credit on the same beat.
     if(b>=n)p[b]|=obs&~g.g[b];
    }else if(law=="absentConfirm")down[b]|=obs&oldLong[b];
   }
  }
  for(int b=0;b<48;b++){
   up[b]&=~i[b];down[b]&=derived[b]&oldLong[b]&~i[b];
   if(b>=n){c.up+=pc(up[b]);c.down+=pc(down[b]);c.learn+=pc(p[b]);}
   g.longer[b]|=up[b];EACH(v,up[b])g.life[b][v]=32;
  }
  g.write({48,8,4,true,wide::World},p,i);
  for(int b=0;b<48;b++){
   g.longer[b]&=~down[b];
   EACH(v,g.longer[b])g.life[b][v]=32;
   EACH(v,down[b])g.life[b][v]=4;
   if(dst&bit(b))g.f[b]&=~((derived[b]&~oldLong[b]&~i[b]&~g.longer[b])|
      (mode==7?(g.derived[b]&~g.longer[b]&~before[b]):0));
  }
  // A simultaneous fork recruits two incidence edges. No reverse bridge.
  B free=pool&~used(g,48);auto snapshot=g.g;
  for(int h=0;h<n;h++){
   EACH(u,i[h])EACH(v,i[h]&~mask(u+1)){
    B match=snapshot[u]&snapshot[v]&pool;
    if(!match&&free){match=free&-free;free^=match;c.recruit++;}
    EACH(m,match){attach(g,u,m);attach(g,v,m);}
   }
  }
  // Two distinct 11 paths must agree on h -> m. Consume the temporary legs.
  Rows fired{};
  for(int h=0;h<n;h++){
   B seen=0;
   EACH(u,i[h]){
    B via=g.f[u]&pool;
    fired[h]|=seen&via;seen|=via;
   }
  }
  for(int h=0;h<n;h++){
   g.f[h]&=ext;
   EACH(m,fired[h]){attach(g,h,m);c.fire++;}
  }
 }
};
