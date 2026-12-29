#include "fold.hpp"
static long allocations;
void* operator new(size_t n){
 allocations++;void *p=malloc(n);if(!p)throw bad_alloc();return p;
}
void operator delete(void*p)noexcept{free(p);}
void operator delete(void*p,size_t)noexcept{free(p);}
Graph narrow(const G&g){
 Graph h;for(int u=0;u<40;u++){
   h.g[u]=g.g[u];h.f[u]=g.f[u];h.derived[u]=g.derived[u];h.longer[u]=g.longer[u];
   memcpy(h.life[u],g.life[u],40);
 }return h;
}
int main(){
 cout<<"mode,law,kind,rollback,signals,neutral,active,packed,allocations,slot47\n";
 for(string law:{"missConfirm","absentConfirm"})for(int m:{6,7})for(int k:{1,2}){
  Core q{6,m,k,law},off{6,m,0,law};
  int signals=0,neutral=0,active=0,rollback=0,packed=0;
  long heap=0;
  for(int ph:{0,1,2}){
    Graph orig;G wide0,g;
    auto tick=[&](B x){
      auto i=pulses(x);R small{};copy_n(i.begin(),6,small.begin());
      step60(orig,6,small,law,m);off.tick(wide0,i);
      auto b=narrow(unpack(pack(wide0)));assert(!memcmp(&b,&orig,2880));rollback++;
      for(int tie=0;tie<4;tie++)assert(vote(orig,tie)==vote(b,tie));
      signals++;
      auto p=pack(g);auto h=unpack(p);
      assert(!memcmp(&h,&g,sizeof g));packed++;
      Stats st;auto old=allocations;
      q.tick(g,i,&st);off.tick(h,i);
      heap+=allocations-old;
      if(!st.born&&!st.reuse){
        assert(!memcmp(&g,&h,sizeof g));
        for(int a:{1,2})for(int s:{3,4})assert(join66(g,s,a,5,~B(63))==join66(h,s,a,5,~B(63)));
        neutral++;
      }else active+=memcmp(&g,&h,sizeof g)!=0;
    };
    mt19937 rng(1);
    for(int t=0;t<512;t++){
      int j=rng()%4,s=3+j/2,a=1+j%2;
      if(ph!=1)tick(ph?0:bit(s));
      tick(bit(a)|(ph?bit(s):0));tick((t<256?9:6)&bit(j)?32:0);tick(0);
    }
  }
  // Occupy 6..46 and ensure the last available vertex can be recruited.
  G z;for(int u=6;u<47;u++)attach(z,u,0);
  q.tick(z,pulses(10));assert(z.g[47]&&unpack(pack(z)).g[47]);
  assert(!heap&&active&&neutral);
  cout<<m<<','<<law<<','<<k<<','<<rollback<<','<<signals<<','<<neutral<<','<<active<<','<<packed<<','<<heap<<",1\n";
 }
}
