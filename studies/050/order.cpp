#define STUDY_LIB
#include "../049/study.cpp"
#include "policy.hpp"
int main(){
 ofstream o("order.csv");o<<"arm,first,last,repeat,original,clean,added,contrast\n";
 for(string a:{"cue","miss","absent"}){
  Order x{0,1,2,3};
  do{
   Case c{a=="cue"?"locked":a=="miss"?"early":"none",1,a=="miss"?9:5,4,x};
   auto run=[&](Tape t){
    B prev=0;Graph g;
    for(B v:t){step50(g,n,edges(prev,v,false),a);prev=v;}
    for(int j=0;j<128;j++)step50(g,n,{},a);
    int clean=1,added=1,diff=1;
    for(B bg:a=="miss"?vector<B>{32,64}:vector<B>{0}){
     auto f=[&](B u){Graph h=g;step50(h,n,edges(0,u|bg,false),a);return h.infer(law)[0]&S;};
     B u=f(2),v=f(4),b=f(0);
     clean&=u==8&&v==16;added&=(u&~b)==8&&(v&~b)==16;diff&=(u&~v)==8&&(v&~u)==16;
    }
    return array<int,3>{clean,added,diff};
   };
   auto base=run(c.tape());Order y{0,1,2,3};
   do{
    auto t=c.tape();Case last{c.noise,1,c.gap,1,y};
    auto l=last.tape();copy(l.begin(),l.end(),t.end()-l.size());
    auto v=run(t);if(x==y)assert(v==base);
    o<<a<<','<<c.id().substr(c.id().size()-5)<<','<<last.id().substr(last.id().size()-5)<<','<<(x==y)<<','<<base[0]<<','<<v[0]<<','<<v[1]<<','<<v[2]<<'\n';
   }while(next_permutation(y.begin(),y.end()));
  }while(next_permutation(x.begin(),x.end()));
 }
}
