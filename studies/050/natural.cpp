#define STUDY_LIB
#include "../049/study.cpp"
#include "policy.hpp"
int main(){
 ofstream o("probes.csv");
 o<<"arm,noise,lag,interval,laps,order,bg,U,V,idle,clean,xy,added,contrast,alone,up,down,cut,blocked,wrong,good,background\n";
 for(string noise:{"none","early","locked","common"})for(int lag:{0,1,2})for(int gap:{5,9,17})for(int laps:{1,4}){
  Order order{0,1,2,3};
  do{
   Case z{noise,lag,gap,laps,order};auto t=z.tape();
   for(string a:{"world","pin","active","ttl128","hit","sole","cue","miss","absent"}){
    Graph g;B prev=0;
    int up=0,down=0,cut=0,blocked=0;
    for(B now:t){
     R i=edges(prev,now,false);prev=now;
     auto old=g;
     R m=step50(g,n,i,a);
     if(a=="cue"||a=="miss"||a=="absent"){
      auto d=changes(old,n,i,a=="miss",a=="absent");
      R full=eligible49(old,n,i,true);
      Graph b=old;step50(b,n,i,"cue");
      Graph ctrl=old;apply49(ctrl,n,i,d.promote);assert(same(ctrl,b));
      Graph restored=old;apply49(restored,n,i,full);step49(old,n,i,"sole");assert(same(restored,old));
      for(int j=0;j<n;j++){
       up+=countB(m[j]);down+=countB(d.demote[j]);blocked+=countB(full[j]&~m[j]);
       assert(!(m[j]&~full[j]));
       if(j==1||j==2)cut+=countB(d.demote[j]&S);
       assert(!(g.derived[j]&g.longer[j]));
       assert((b.longer[j]^g.longer[j])==d.demote[j]);
      }
     }
    }
    for(int j=0;j<128;j++)step50(g,n,{},a);
    auto f=[&](int u,int l,B bg){
      Graph h=g;B now=bg|(u?bit(u):0);
      if(l)step50(h,n,edges(0,now,false),a);
      if(l==2)step50(h,n,edges(now,0,false),a);
      return h.infer(law)[0]&S;
    };
    auto ok=[](B u,B v){return u==bit(3)&&v==bit(4);};
    for(B bg:noise=="early"&&lag?vector<B>{32,64}:vector<B>{0}){
     B u=f(1,lag,bg),v=f(2,lag,bg),b=f(0,lag,bg);
     auto l=g.longer;
     o<<a<<','<<z.id()<<','<<bg<<','<<(u>>3)<<','<<(v>>3)<<','<<(b>>3)<<','<<ok(u,v)<<','<<ok(u&24,v&24)<<','<<ok(u&~b,v&~b)<<','<<ok(u&~v,v&~u)<<','<<ok(f(1,1,0),f(2,1,0))<<','<<up<<','<<down<<','<<cut<<','<<blocked<<','<<countB(l[1]&16)+countB(l[2]&8)<<','<<countB(l[1]&8)+countB(l[2]&16)<<','<<countB(l[1]&96)+countB(l[2]&96)<<'\n';
    }
   }
  }while(next_permutation(order.begin(),order.end()));
 }
}
