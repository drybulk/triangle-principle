#include "core.hpp"
static long allocs;
void* operator new(size_t n){allocs++;if(auto p=malloc(n))return p;throw bad_alloc();}
void operator delete(void*p)noexcept{free(p);}
void operator delete(void*p,size_t)noexcept{free(p);}
Rows input(B x,bool bi){Rows i{};i[0]=x;return bi?pulses(x):i;}
Rows pairIn(int j,bool bi){return input(bit(1+j%2)|bit(3+j/2),bi);}
int main(){
 ofstream check("guard.csv");
 check<<"mode,law,rollback,null,active,allocs,refute,priority,sufficient,nullRefute\n";
 for(int mode:{6,7})for(string law:{"missConfirm","absentConfirm"}){
  const string next="sufficient";Kernel q{6,mode,next,5,0,1},orig{6,mode,law};
  int diffMiss=0,diffCo=0,diffClock=0,back=0,neutral=0,active=0;long heap=0;
  for(int bi:{0,1})for(int seed=0;seed<24;seed++){
   Packed state;Graph old;G off;mt19937 rng(45100+seed);
   int arr[4];Count c;
   for(int half:{0,1}){
    c={};int goal=half?6:9;
    for(int t=32*half;t<32*(half+1);t++){
     if(t%4==0){iota(arr,arr+4,0);for(int j=3;j>0;j--)swap(arr[j],arr[rng()%(j+1)]);}
     int j=arr[t%4],p=0;G g=unpack(state);
     auto tick=[&](Rows i){
      G shadow=g,one=g,two=g,three=g;Count d;auto start=allocs;
      q.tick(g,i,true,c);orig.tick(shadow,i,false,d);orig.tick(off,i,false,d);
      Kernel{6,mode,next,5,0,0}.tick(one,i,true,d);
      Kernel{6,mode,next,5,1,1}.tick(two,i,true,d);
      const string miss="missConfirm";Kernel{6,mode,miss,5,0,1}.tick(three,i,true,d);
      heap+=allocs-start;
      diffMiss+=memcmp(&three,&g,sizeof g)!=0;
      diffCo+=memcmp(&one,&g,sizeof g)!=0;
      diffClock+=memcmp(&two,&g,sizeof g)!=0;
      R small{};copy_n(i.begin(),6,small.begin());step60(old,6,small,law,mode);
      Graph narrow;G b=unpack(pack(off));
      for(int u=0;u<40;u++){
       narrow.g[u]=b.g[u];narrow.f[u]=b.f[u];narrow.derived[u]=b.derived[u];narrow.longer[u]=b.longer[u];
       memcpy(narrow.life[u],b.life[u],40);
      }
      assert(!memcmp(&old,&narrow,2880));back++;
      if(!used(shadow,48) && !used(g,48))assert(!memcmp(&g,&shadow,sizeof g));
      active+=memcmp(&g,&shadow,sizeof g)!=0;
     };
     tick(pairIn(j,bi));tick(input(goal&bit(j)?32:0,bi));tick({});state=pack(g);
    }
   }
  }
  G a,b;Count d;Kernel audit{6,mode,next,5,0,0};
  G blank;Count counts;
  for(int t=0;t<128;t++){
    auto v=blank,w=blank;Rows i=pulses(bit(1));
    Kernel{6,mode,next,5,0,0}.tick(v,i,true,counts);q.tick(w,i,true,counts);
    assert(!memcmp(&v,&w,sizeof v)&&q.predict(v)==q.predict(w));blank=w;
  }
  assert(!counts.evict&&!counts.recruit);
  for(int t=0;t<128;t++){
   Rows i=t%3==0?pulses(bit(1)):Rows{};
   const string miss="missConfirm";Kernel{6,mode,miss,5,0,0}.tick(a,i,true,d);q.tick(b,i,true,d);
   assert(!memcmp(&a,&b,sizeof a)&&audit.predict(a)==q.predict(b));neutral++;
  }

  assert(diffCo&&active&&!heap&&!d.fire&&!d.recruit);
  check<<mode<<','<<law<<','<<back<<','<<neutral<<','<<active<<','<<heap<<','<<diffCo<<','<<diffClock<<','<<diffMiss<<",128"<<'\n';
 }
}
