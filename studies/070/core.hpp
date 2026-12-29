#pragma once
#include "base.hpp"
struct Count{int recruit=0,fire=0,learn=0,up=0,down=0,readC=0;};
struct Kernel{
 int n,mode; const string &law; int gate=0,local=0;
 Rows predict(const G&g,Rows*multiple=nullptr,Count*cnt=nullptr,Rows*inner=nullptr)const{
  Rows p{}; B ext=mask(n);
  for(int h=0;h<n;h++){
   B joint=0,known=0,near=0,direct=0,obs=0;
   if(local==1||local==2||local>=4)EACH(u,ext&~bit(h))if(g.g[u]&g.f[h]&~ext)near|=g.g[u];
   if(local>=4){B r=near;EACH(u,ext&~bit(h))if(g.g[u]&r&~ext)near|=g.g[u];}
   EACH(b,g.g[h]){
    bool active=g.f[h]&bit(b);
    B v=(active?g.g[b]^g.f[b]:(b<n?g.f[b]:0))&ext&~bit(h);
    if(b>=n){
     if(inner)(*inner)[h]|=joint&v;
     if(cnt)cnt->readC+=pc(v&g.longer[b]);
     joint|=v;if(!local||local==3||(near&bit(b)))known|=g.longer[b];
    }
    else if(active&&(local==1||local==3))direct|=v&~g.derived[b];
    if(local>=4&&b<n){B o=g.g[b]&~g.derived[b]&ext&~bit(h);obs|=o;if(g.life[h][b]&16)direct|=o;}
    if(multiple)(*multiple)[h]|=p[h]&v;
    p[h]|=v;
   }
   if(g.f[h]&~ext)p[h]=(p[h]&~known)|joint|(local<4?direct:0);
   if(local>=4&&(local==4||known)&&(g.f[h]&~ext))p[h]=(p[h]&~obs)|direct;
  }
  return p;
 }
 void tick(G&g,const Rows&i,bool enable,Count&c)const{
  Rows fresh=i,prior{};for(int h=0;h<n;h++)EACH(v,g.g[h]&mask(n)){
   auto &x=g.life[h][v];if(x&16)prior[h]|=bit(v);
   if(x&80)fresh[h]&=~bit(v);
  }
  if(!enable){wide::step60(g,48,i,law,mode);return;}
  B ext=mask(n),pool=mask(48)^ext,dst=0,seen=0,bound=0;
  Rows multi{},inner{},p=predict(g,&multi,&c,&inner),up{},down{};
  Rows incoming=gate>=3?fresh:i;for(int h=0;h<n;h++)incoming[h]&=~(gate==1?p[h]:gate==2?g.f[h]:0);
  for(int h=0;h<n;h++)EACH(v,g.g[h]&ext)g.life[h][v]&=~80;
  auto before=g.g,derived=g.derived,oldLong=g.longer;
  for(int h=0;h<n;h++)if(i[h]||(law=="sufficient"&&(g.f[h]&pool))){
   dst|=i[h];if(i[h])seen|=i[h]|bit(h);
   EACH(b,g.g[h]){
    B obs=i[h]&~bit(h),quiet=~g.f[b]&~bit(h);
    if(g.f[h]&bit(b)){
     up[b]|=obs&~(b>=n?inner:multi)[h]&quiet&derived[b]&~oldLong[b];
     if(law=="missConfirm"||(law=="sufficient"&&(i[h]||b>=n)))down[b]|=quiet&oldLong[b]&~obs;
     if(b>=n)p[b]|=obs&~g.g[b]&(gate>=4?fresh[h]:ext);
    }else if(law=="absentConfirm")down[b]|=obs&oldLong[b];
   }
  }
  EACH(m,pool)if((oldLong[m]|up[m])&~down[m])bound|=bit(m);
  for(int b=0;b<48;b++){
   if(b<n){up[b]|=before[b]&bound&~oldLong[b];down[b]=(down[b]&ext)|(oldLong[b]&pool&~bound);}
   if(gate!=6)EACH(v,before[b]&~oldLong[b]&(b<n?(seen&bit(b)?0:pool):ext&~seen))if(gate!=7||b>=n||g.g[v])++g.life[b][v];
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
  if(gate>=3)for(int h=0;h<n;h++)EACH(v,i[h])g.life[h][v]|=16;
  if(gate>=5)for(int h=0;h<n;h++)EACH(v,prior[h]&g.g[h])g.life[h][v]|=64;
  B free=pool&~used(g,48);auto snapshot=g.g;
  for(int h=0;h<n;h++)EACH(u,gate>=4?fresh[h]:i[h])EACH(v,(gate>=4?fresh[h]:i[h])&~mask(u+1)){
    B match=snapshot[u]&snapshot[v]&pool; if(!match&&free&&(!gate||(pc(incoming[h])==2&&(incoming[h]&bit(u))&&(incoming[h]&bit(v))))){match=free&-free;free^=match;c.recruit++;}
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
