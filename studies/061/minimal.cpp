// Existence tests only. Use the original motor votes, tie order, C mask and writes.
#include "../060/graph.cpp"
#include <iostream>
#include <vector>
using namespace std;
using Output=array<int,21>;
constexpr B pos=32;
static int tie54(int t){
 uint32_t s=54;
 for(int j=0;j<=t;j++)s=s*1664525u+1013904223u;
 return s>>30;
}
static Output act(Graph&g,int mode,int t,B mask,int force=-1){
 Output z{};decide(&g,"absentConfirm",mask,tie54(t),mode,z.data(),force);
 return z;
}
static void pulse(Graph&g,int mode,B mask){
 R i{};i[0]=mask;EACH(k,mask)i[k]=1;
 step60(g,N,i,"absentConfirm",mode);
}
static B via45(const Graph&g){
 B piv=0;
 EACH(b,g.g[4])if((g.g[b]&pos)&&(bool(g.f[4]&bit(b))!=bool(g.f[b]&pos)))piv|=bit(b);
 return piv;
}
static bool hasC(const Graph&g){return g.g[4]&g.derived[4]&g.longer[4]&pos;}
static void free_case(int m,const vector<B>& prefix){
 Graph g;
 int p=prefix.size(),last=0;
 for(int t=0;t<p;t++){
   assert(bool(prefix[t]&pos)==(last==4));
   last=act(g,m,t,prefix[t])[0];
 }
 assert(hasC(g)&&last!=4);
 Graph mid[2];
 int control=m==6?3:2;
 for(int i=0;i<2;i++){
   B x=bit(9)|(i?bit(7):0);
   Graph full=g;
   auto z=act(full,m,p,x);
   assert(z[0]==control&&!z[1]&&!z[2]&&z[3]==4&&z[16]&&z[17]);
   mid[i]=g;pulse(mid[i],m,x);
   Graph after=mid[i];pulse(after,m,bit(control));
   assert(!memcmp(&full,&after,sizeof full));
 }
 assert((mid[0].f[7]&pos)&&!(mid[1].f[7]&pos));
 if(m==6)assert((g.g[7]&g.derived[7]&~g.longer[7]&pos));
 // Swap only one activity bit before the common motor command is written.
 for(int swap=0;swap<=1;swap++)for(int i=0;i<2;i++){
   if(swap&&m==7&&!i)continue; // 0->7 is not stored on this branch.
   Graph h=mid[i];
   if(swap){
      int a=m==6?7:0,b=m==6?5:7;
      assert((h.g[a]&bit(b))&&((h.f[a]^mid[1-i].f[a])&bit(b)));
      h.f[a]^=(h.f[a]^mid[1-i].f[a])&bit(b);
   }
   pulse(h,m,bit(control));
   B piv=via45(h);
   auto z=act(h,m,p+1,0);
   cout<<"mode="<<m<<" p="<<p<<" input7="<<i<<" swap="<<swap<<" via="<<piv
       <<" F="<<z[17]<<" vote="<<z[1]<<" cmd="<<z[0]<<" noC="<<z[19]<<endl;
   assert(z[16]&&z[17]==bool(piv)&&!z[2]);
   if(!swap){
     assert(piv==(m==6?(i?0:6):(i?128:0)));
     assert(z[1]==(m==6?(i?8:4):(i?0:8)));
     assert(z[0]==(piv?3:4)&&z[19]==(piv?0:3));
   }else if(m==6) assert(z[0]==(i?3:4));
   else if(i) assert(z[0]==4);
 }
}
static void four(int mode){
 Graph g;
 for(int t=0;t<=3;t++)act(g,mode,t,t?pos:0,4);
 assert(hasC(g));
 for(int i=0;i<2;i++){
   Graph h=g;
   auto z=act(h,mode,4,i?bit(7):0);
   assert(z[0]==4&&z[1]==8);
   z=act(h,mode,5,0);
   assert(z[0]==4&&!z[1]);
   B piv=via45(h);
   z=act(h,mode,6,0);
   cout<<"four mode="<<mode<<" input7="<<i<<" via="<<piv<<" cmd="<<z[0]<<endl;
   assert(piv==(i?(mode==6?129:1):0));
   assert(z[16]&&z[17]==i&&z[0]==(i?3:4)&&z[19]==(i?0:3));
 }
}
int main(){
 free_case(6,{0,0,128,160,128,32,32,128,128,32,160});
 free_case(7,{0,0,0,160,128,160,160,0,32,32});
 four(6);four(7);
}
