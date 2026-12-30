#include "core.hpp"
int main(){
 cout<<"seed,window,gate,legacy,rows,first,firstSize,peak,full,fullTick,fire,up,down,born,free,readC,wide,atOnce,evict,denied,errors,refute,refuted,released\n";
 const string law="sufficient";
 for(int seed:{3,4})for(int window:{0,1}){
  ifstream in("field-"+to_string(seed)+"-"+to_string(window)+".txt");assert(in);
  B x;int a;vector<pair<B,int>> data;while(in>>x>>a)data.push_back({x,a});
  for(int gate:{1,4,5})for(int legacy:{0,1})for(int refute:{0,1}){
   Kernel q{39,7,law,gate,legacy,refute};G g;Count c;
   int step=0,first=0,high=0,peak=0,full=0,ff=0,lost=0,wide=0,atOnce=0;
   for(auto [obs,act]:data)for(B v:{obs,bit(act)}){
    B prev=used(g,48)&~mask(39);
    q.tick(g,pulses(v),true,c);
    B now=used(g,48)&~mask(39);step++;
    lost+=pc(prev&~now);
    int n=pc(now);peak=max(peak,n);full+=n==9;
    if(n==9&&!ff)ff=step;
    if(!prev&&n==9)atOnce++;
    if(pc(v)>=5){wide++;if(!first){first=step;high=n;}}
   }
   cout<<seed<<','<<window<<','<<gate<<','<<legacy<<','<<data.size()<<','<<first<<','<<high<<','<<peak<<','<<full<<','<<ff<<','<<c.fire<<','<<c.up<<','<<c.down<<','<<c.recruit<<','<<lost<<','<<c.readC<<','<<wide<<','<<atOnce<<','<<c.evict<<','<<c.denied<<','<<c.errors<<','<<refute<<','<<c.refuted<<','<<c.released<<'\n';
  }
 }
}
