// Repeat the sole setting with a two-half exact window. Compare a matched stationary tape.
#include "fold.hpp"
int main(){
 string name="missConfirm";Core q{6,6,1,name};
 cout<<"seed,t,drift,fixed,inner00,inner01,inner10,inner11,cMask,sameState\n";
 for(int seed=0;seed<24;seed++){
  G g[2];mt19937 rng(45100+seed);int arr[4];bool first=false;
  ostringstream lines;
  for(int t=0;t<64;t++){
   if(!(t%4)){iota(arr,arr+4,0);for(int i=3;i>0;i--)swap(arr[i],arr[rng()%(i+1)]);}
   int j=arr[t%4],tab[2]{},truth=t<32?9:6;B who[4]{},C=0;
   auto action=[](int l){int s=3+l/2,a=1+l%2;auto i=pulses(bit(s)|bit(a));i[s]|=bit(a);return i;};
   for(int d:{0,1})for(int l=0;l<4;l++){
     int s=3+l/2,a=1+l%2;auto h=g[d];q.tick(h,action(l));
     B b=join66(h,s,a,5,mask(48)^63);if(b)tab[d]|=1<<l;
     if(!d){who[l]=b;EACH(m,b)if(h.longer[m]&32)C|=bit(l);}
   }
   if(t<32&&tab[0]==9)first=true;
   lines<<seed<<','<<t<<','<<tab[0]<<','<<tab[1];
   for(B b:who)lines<<','<<b;
   lines<<','<<C<<','<<(!memcmp(g,g+1,sizeof(G)))<<'\n';
   for(int d:{0,1}){
     q.tick(g[d],action(j));q.tick(g[d],pulses((bit(j)&(d?9:truth))?32:0));q.tick(g[d],{});
   }
  }
  if(first)cout<<lines.str();
 }
}
