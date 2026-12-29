#include "base.hpp"
int main(){
 cout<<"mode,test,t,input,stored0m,F0m,F01,F03,F20,F40,via1,via3,via20,via40,stored2m,stored4m\n";
 for(int mode:{6,7}){
 for(int test:{0,1,2,3}){ G g;string arm="missConfirm";B M=bit(6);
  int t=0;
  for(int x:{10,test==0?18:test==1?10:30,test==1?0:(mode==6?0:20),0}){
   auto a=path(g,0,6),b=path(g,2,6),c=path(g,4,6);
   wide::step60(g,48,pulses(x),arm,mode);
   if(!t){attach(g,1,6);attach(g,3,6);}
   if(t==2&&test==3){g.g[0]&=~M;g.derived[0]&=~M;g.f[0]&=~M;g.life[0][6]=0;}
   cout<<mode<<","<<test<<","<<t<<','<<x;
   for(auto v:{g.g[0]&M,g.f[0]&M,g.f[0]&2,g.f[0]&8,g.f[2]&1,g.f[4]&1,a&2,a&8,b&1,c&1,g.g[2]&M,g.g[4]&M})cout<<','<<!!v;
   cout<<'\n';t++;
  }
  assert(bool(g.g[4]&M)==!(test%2));assert(g.g[1]&g.g[3]&M);
  }
 }
}
