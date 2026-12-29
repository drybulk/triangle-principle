#include "../068/core.hpp"
#include "world.hpp"
int main(){
 cout<<"mode,law,bi,eligible,blocked,externalD,nonDOnly,promoted,actual,internal,external,spoiled,rescued,bothWrong,extraFP,extraD,extraNonD,shared,sharedD\n";
 for(int mode:{6,7})for(string law:{"missConfirm","absentConfirm"})for(int bi:{0,1}){
  Kernel q{6,mode,law,true,true};
  int a[16]{};
  for(int seed=0;seed<24;seed++){
   G g;Count c;Tape tape(seed);
   for(int t=0;t<64;t++){
    int goal=t<32?9:6,j=tape.v[t],all=0,in=0,out=0;
    for(int l=0;l<4;l++){
     G b=g;Count d;q.tick(b,pairIn(l,bi),true,d);
     Rows multi{};bool vote=q.predict(b,&multi)[0]&32;
     B inner=b.f[0]&~B(63);bool has=false,ex=false,der=false;
     EACH(m,inner)has|=quiet66(b,m,5);
     EACH(x,b.g[0]&63)if(bool(b.f[0]&bit(x))!=bool(b.f[x]&32)&&(b.g[x]&32)){
      ex=true;der|=bool(b.derived[x]&~b.longer[x]&32);
     }
     assert(vote==(has||ex));if(vote)all|=1<<l;if(has)in|=1<<l;if(ex)out|=1<<l;
     if(has&&ex){a[14]++;a[15]+=der;}
     if(!(goal&bit(l))&&ex&&!has){a[11]++;a[12]+=der;a[13]+=!der;}
     if(j==l&&(goal&bit(l)))EACH(m,inner)if(quiet66(b,m,5)&&!(b.longer[m]&32)){
      a[0]++;if(multi[0]&32){assert(ex);a[1]++;a[der?2:3]++;}
     }
    }
    a[5]+=all==goal;a[6]+=in==goal;a[7]+=out==goal;
    a[8]+=in==goal&&all!=goal;a[9]+=in!=goal&&all==goal;a[10]+=in!=goal&&all!=goal;
    q.tick(g,pairIn(j,bi),true,c);q.tick(g,input(goal&bit(j)?32:0,bi),true,c);q.tick(g,{},true,c);
   }
   a[4]+=c.up;
  }
  assert(a[0]==a[1]+a[4]);cout<<mode<<','<<law<<','<<bi;for(int x:a)cout<<','<<x;cout<<'\n';
 }
}
