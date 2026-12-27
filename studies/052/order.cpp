#include "test.hpp"
int main(){
 ofstream o("orders.csv");o<<"arm,first,last,repeat,original,clean,added,contrast\n";
 for(string a:arms){
  Order x{0,1,2,3};
  do{
   auto m=base(a);
   Case c{m=="cue"?"locked":m=="miss"?"early":"none",1,m=="miss"?9:5,4,x};
   auto run=[&](Tape t){
    B prev=0;Graph s;
    for(B v:t){step52(s,n,edges(prev,v,false),a);prev=v;}
    wait51(s,a);return Probe(s,a,c);
   };
   auto ref=run(c.tape());Order y{0,1,2,3};
   do{
    auto t=c.tape();Case last{c.noise,1,c.gap,1,y};
    auto l=last.tape();copy(l.begin(),l.end(),t.end()-l.size());
    auto v=run(t);
    o<<a<<','<<c.id().substr(c.id().size()-5)<<','<<last.id().substr(last.id().size()-5)<<','<<(x==y)<<','<<ref.clean<<','<<v.clean<<','<<v.added<<','<<v.contrast<<'\n';
   }while(next_permutation(y.begin(),y.end()));
  }while(next_permutation(x.begin(),x.end()));
 }
}
