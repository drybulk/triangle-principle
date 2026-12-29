#include "core.hpp"
#include "world.hpp"
int main(){
 cout<<"mode,t,phase,pair,m,s,a,h,y,C,preFree,postFree,match\n";
 string law="sufficient";for(int mode:{6,7}){Kernel q{6,mode,law,true,true};Tape tape(11);Count c;G g;
 int m=-1;
 for(int t=0;t<64;t++){
  if(t==32){assert(pc(role(g,0))==1);m=__builtin_ctzll(role(g,0));}
  int j=tape.v[t];
  int phase=0;
  for(auto i:{pairIn(j,1),input((t<32?9:6)&bit(j)?32:0,1),Rows{}}){
   B seen=0;for(int h=0;h<6;h++)if(i[h])seen|=i[h]|bit(h);
   bool free=false;
   if(m>=0&&!(g.longer[m]&32)&&!(g.f[0]&bit(m))){
    free=true;
    for(int h=0;h<6;h++){
     if((g.g[h]&bit(m))&&(!(seen&bit(h))||g.life[h][m]>1))free=false;
     if((g.g[m]&bit(h))&&(!(seen&bit(h))||g.life[m][h]>1))free=false;
    }
   }
   int recruit=c.recruit;q.tick(g,i,true,c);
   if(m>=0){
    if(free&&used(g,48)&bit(m))assert(c.recruit>recruit);
    cout<<mode<<','<<t<<','<<phase<<','<<j<<','<<m;
    for(int h:{3,1,0})cout<<','<<int(g.life[h][m]);
    cout<<','<<int(g.life[m][5])<<','<<!!(cs(g)&bit(m))<<','<<free<<','<<!(used(g,48)&bit(m))<<','<<identity(g,m)<<'\n';
   }
   phase++;
  }
 }
 }
}
