#pragma once
#include "base.hpp"
struct Count{int recruit=0,fire=0,learn=0,up=0,down=0,readC=0,evict=0,denied=0,errors=0,refuted=0,released=0;};
struct Kernel{
 int n,mode; const string &law; int gate=5,legacy=0,refute=1;
 Rows predict(const G&g,Rows*multiple=nullptr,Count*cnt=nullptr,Rows*inner=nullptr)const{
  Rows p{}; B ext=mask(n);
  for(int h=0;h<n;h++){
   B joint=0,old=0;
   EACH(b,g.g[h]){
    bool active=g.f[h]&bit(b);
    B v=(active?g.g[b]^g.f[b]:(b<n?g.f[b]:0))&ext&~bit(h);
    if(b>=n){
     if(inner)(*inner)[h]|=joint&v;
     if(cnt)cnt->readC+=pc(v&g.longer[b]);
     joint|=v;old|=g.longer[b];
    }
    if(multiple)(*multiple)[h]|=p[h]&v;
    p[h]|=v;
   }
   if(legacy&&(g.f[h]&~ext))p[h]=(p[h]&~old)|joint;
  }
  return p;
 }
 void tick(G&g,const Rows&i,bool enable,Count&c)const{
  if(!enable){wide::step60(g,48,i,law,mode);return;}
  B ext=mask(n),pool=mask(48)^ext,dst=0,seen=0,bound=0,drop=0;
  Rows multi{},inner{},p=predict(g,&multi,&c,&inner),up{},down{},reject{};
  auto act=g.f,before=g.g,derived=g.derived,oldLong=g.longer;
  for(int h=0;h<n;h++)if(i[h]||(law=="sufficient"&&(g.f[h]&pool))){
   dst|=i[h];if(i[h])seen|=i[h]|bit(h);
   EACH(b,g.g[h]){
    B obs=i[h]&~bit(h),quiet=~g.f[b]&~bit(h);
    if(g.f[h]&bit(b)){
     up[b]|=obs&~(b>=n?inner:multi)[h]&quiet&derived[b]&~oldLong[b];
     if(law=="missConfirm"||(law=="sufficient"&&(i[h]||b>=n)))down[b]|=quiet&oldLong[b]&~obs;
     if(b>=n){p[b]|=obs&~g.g[b];if(refute&&law=="sufficient")reject[b]|=quiet&derived[b]&~oldLong[b]&~obs;}
    }else if(law=="absentConfirm")down[b]|=obs&oldLong[b];
   }
  }
  EACH(m,pool)if((oldLong[m]|up[m])&~down[m])bound|=bit(m);
  for(int b=0;b<48;b++){
   if(b<n){up[b]|=before[b]&bound&~oldLong[b];down[b]=(down[b]&ext)|(oldLong[b]&pool&~bound);}
   EACH(v,before[b]&~oldLong[b]&(b<n?(seen&bit(b)?0:pool):ext&~seen))if(!gate||b>=n||g.g[v])++g.life[b][v];
   up[b]&=~i[b];down[b]&=derived[b]&oldLong[b]&~i[b];
   EACH(z,reject[b]&=~up[b]){g.life[b][z]=1;c.refuted++;}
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
  EACH(m,pool)if(reject[m]&&!g.g[m]){drop|=bit(m);c.released++;}
  if(drop)for(int u=0;u<n;u++){assert(!(g.longer[u]&drop));g.g[u]&=~drop;g.f[u]&=~drop;g.derived[u]&=~drop;EACH(m,drop)g.life[u][m]=0;}
  auto snapshot=g.g;B free=pool&~used(g,48),cold=pool&~(free|bound);Rows fired{};
  for(int u=0;u<48;u++){cold&=~g.f[u];if(g.f[u])cold&=~bit(u);}
  for(int h=0;h<n;h++){
   B err=i[h]&~p[h],cue=gate==5?act[h]&ext:i[h];c.errors+=pc(err);
   if(gate<2||err)EACH(u,cue)EACH(v,cue&~mask(u+1)){
    B match=snapshot[u]&snapshot[v]&pool;if(match){cold&=~match;continue;}
    if(!free&&cold&&gate>=4){
     B r=cold&-cold;cold^=r;free=r;c.evict++;
     for(int j=0;j<48;j++){B del=bit(j)==r?g.g[j]:r;assert(!(del&g.longer[j]));
      snapshot[j]&=~del;g.g[j]&=~del;g.derived[j]&=~del;EACH(k,del)g.life[j][k]=0;}
    }
    if(!free){c.denied++;continue;}
    int m=__builtin_ctzll(free);free^=bit(m);c.recruit++;
    attach(g,u,m);attach(g,v,m);
    if(gate==5){g.f[u]&=~bit(m);g.f[v]&=~bit(m);EACH(z,err)attach(g,m,z);}
   }
   B seen=0;EACH(u,i[h]){B via=(gate==5?snapshot[u]:g.g[u])&pool;fired[h]|=seen&via;cold&=~fired[h];seen|=via;}
   EACH(m,fired[h])EACH(u,i[h])if(g.g[u]&bit(m))attach(g,u,m);
  }
  for(int h=0;h<n;h++){g.f[h]&=ext;EACH(m,fired[h]){attach(g,h,m);c.fire++;}}
 }
};
