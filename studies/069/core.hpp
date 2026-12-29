#pragma once
#include "base.hpp"
struct Count{int recruit=0,fire=0,learn=0,up=0,down=0,readC=0;};
struct Kernel{
 int n,mode; const string &law; bool split=false,priority=false;
 Rows predict(const G&g,Rows*multiple=nullptr,Count*cnt=nullptr,Rows*inner=nullptr)const{
  Rows p{}; B ext=mask(n);
  for(int h=0;h<n;h++){
   B joint=0,known=0;
   EACH(b,g.g[h]){
    bool active=g.f[h]&bit(b);
    B v=(active?g.g[b]^g.f[b]:(b<n?g.f[b]:0))&ext&~bit(h);
    if(b>=n){
     if(inner)(*inner)[h]|=joint&v;
     if(cnt)cnt->readC+=pc(v&g.longer[b]);
     joint|=v;known|=g.longer[b];
    }
    if(multiple)(*multiple)[h]|=p[h]&v;
    p[h]|=v;
   }
   if(priority&&(g.f[h]&~ext))p[h]=(p[h]&~known)|joint;
  }
  return p;
 }
 void tick(G&g,const Rows&i,bool enable,Count&c)const{
  if(!enable){wide::step60(g,48,i,law,mode);return;}
  B ext=mask(n),pool=mask(48)^ext,dst=0,seen=0,bound=0;
  Rows multi{},inner{},p=predict(g,&multi,&c,&inner),up{},down{};
  auto before=g.g,derived=g.derived,oldLong=g.longer;
  for(int h=0;h<n;h++)if(i[h]||(law=="sufficient"&&(g.f[h]&pool))){
   dst|=i[h];if(i[h])seen|=i[h]|bit(h);
   EACH(b,g.g[h]){
    B obs=i[h]&~bit(h),quiet=~g.f[b]&~bit(h);
    if(g.f[h]&bit(b)){
     up[b]|=obs&~(split&&b>=n?inner:multi)[h]&quiet&derived[b]&~oldLong[b];
     if(law=="missConfirm"||(law=="sufficient"&&(i[h]||b>=n)))down[b]|=quiet&oldLong[b]&~obs;
     if(b>=n)p[b]|=obs&~g.g[b];
    }else if(law=="absentConfirm")down[b]|=obs&oldLong[b];
   }
  }
  EACH(m,pool)if((oldLong[m]|up[m])&~down[m])bound|=bit(m);
  for(int b=0;b<48;b++){
   if(b<n){up[b]|=before[b]&bound&~oldLong[b];down[b]=(down[b]&ext)|(oldLong[b]&pool&~bound);}
   EACH(v,before[b]&~oldLong[b]&(b<n?(seen&bit(b)?0:pool):ext&~seen))++g.life[b][v];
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
  B free=pool&~used(g,48);auto snapshot=g.g;
  for(int h=0;h<n;h++)EACH(u,i[h])EACH(v,i[h]&~mask(u+1)){
    B match=snapshot[u]&snapshot[v]&pool; if(!match&&free){match=free&-free;free^=match;c.recruit++;}
    EACH(m,match){attach(g,u,m);attach(g,v,m);}
  }
  Rows fired{};
  for(int h=0;h<n;h++){
   B seen=0; EACH(u,i[h]){
    B via=g.f[u]&pool; fired[h]|=seen&via;seen|=via;
   }
  }
  for(int h=0;h<n;h++){
   g.f[h]&=ext;
   EACH(m,fired[h]){attach(g,h,m);c.fire++;}
  }
 }
};
