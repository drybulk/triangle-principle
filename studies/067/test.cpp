#include "core.hpp"
static long allocs;
void* operator new(size_t n){allocs++;if(auto p=malloc(n))return p;throw bad_alloc();}
void operator delete(void*p)noexcept{free(p);}
void operator delete(void*p,size_t)noexcept{free(p);}
Rows input(B x,bool bi){Rows i{};i[0]=x;return bi?pulses(x):i;}
Rows pairIn(int j,bool bi){return input(bit(1+j%2)|bit(3+j/2),bi);}
int main(){
 ofstream check("guard.csv"),trace("trace.csv");
 check<<"mode,law,rollback,null,active,allocs\n";
 trace<<"mode,law,bi,seed,t,pair,target,table,Cbefore,Cafter,entryAfter,promote,readC,hitAtResponse\n";
 cout<<"mode,law,bi,seed,half,exact,reverse,maxRun,up,down,readC,births,fire,learn,accessibleC,pass\n";
 for(int mode:{6,7})for(string law:{"missConfirm","absentConfirm"}){
  Kernel q{6,mode,law};
  int back=0,neutral=0,active=0;long heap=0;
  for(int bi:{0,1})for(int seed=0;seed<24;seed++){
   Packed state;Graph old;G off;mt19937 rng(45100+seed);
   bool both=true,promoted=false;int arr[4];Count c;
   for(int half:{0,1}){
    c={};int goal=half?6:9,yes=0,no=0,run=0,best=0,accessible=0;
    for(int t=32*half;t<32*(half+1);t++){
     if(t%4==0){iota(arr,arr+4,0);for(int j=3;j>0;j--)swap(arr[j],arr[rng()%(j+1)]);}
     int j=arr[t%4],p=0;G g=unpack(state);
     auto tally=[&](bool entry){
      int z=0;for(int m=6;m<48;m++)if(g.longer[m]&32){
       int n=0;for(int l=1;l<5;l++)n+=!!(g.g[l]&bit(m));z+=!entry||n>=2;
      }return z;
     };
     int pre=tally(false);accessible+=tally(true);
     for(int l=0;l<4;l++){
      G b=g;Count d;q.tick(b,pairIn(l,bi),true,d);
      if(q.predict(b)[0]&32)p|=1<<l;
     }
     yes+=p==goal;no+=p==(goal^15);run=p==goal?run+1:0;best=max(best,run);
     auto tick=[&](Rows i){
      G shadow=g;Count d;auto start=allocs;
      q.tick(g,i,true,c);q.tick(shadow,i,false,d);q.tick(off,i,false,d);
      heap+=allocs-start;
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
     int up=c.up,r=c.readC;
     tick(pairIn(j,bi));int hit=!!(q.predict(g)[0]&32);assert(hit==!!(p&bit(j)));
     tick(input(goal&bit(j)?32:0,bi));
     if(seed==0||up!=c.up)trace<<mode<<','<<law<<','<<bi<<','<<seed<<','<<t<<','<<j<<','<<goal<<','<<p<<','<<pre<<','<<tally(false)<<','<<tally(true)<<','<<c.up-up<<','<<c.readC-r<<','<<hit<<'\n';
     tick({});state=pack(g);
    }
    both&=best>=4;promoted|=c.up>0;
    cout<<mode<<','<<law<<','<<bi<<','<<seed<<','<<half<<','<<yes<<','<<no<<','<<best<<','<<c.up<<','<<c.down<<','<<c.readC<<','<<c.recruit<<','<<c.fire<<','<<c.learn<<','<<accessible<<','<<(half&&both&&promoted)<<'\n';
   }
  }
  G a,b;Count d;
  for(int t=0;t<128;t++){
   Rows i=t%3?pulses(bit(1+t%5)):Rows{};
   q.tick(a,i,false,d);q.tick(b,i,true,d);
   assert(!memcmp(&a,&b,sizeof a)&&a.infer({48,8,4,true,wide::World})==q.predict(b));neutral++;
  }
  assert(active&&!heap&&!d.fire&&!d.recruit);
  check<<mode<<','<<law<<','<<back<<','<<neutral<<','<<active<<','<<heap<<'\n';
 }
}
