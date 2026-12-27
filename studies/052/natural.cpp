#include "test.hpp"
int main(){
 static_assert(sizeof(Graph)==2880);
 ofstream o("runs.csv"),raw("bg.csv");
 string head="arm,noise,lag,interval,laps,order";
 raw<<head<<",bg,clean,xy,added,contrast\n";
 o<<head<<",clean,xy,added,contrast,masks,up,down,confirm,repeat,protected,wrong,good,background\n";
 for(string noise:{"none","early","locked","common"})for(int lag:{0,1,2})for(int gap:{5,9,17})for(int laps:{1,4}){
  Order order{0,1,2,3};
  do{
   Case z{noise,lag,gap,laps,order};auto t=z.tape();
   for(auto a:arms){
    Graph g;B prev=0;int up=0,down=0,confirm=0,repeat=0,shield=0;
    for(B now:t){
     R i=edges(prev,now,false);prev=now;auto old=g;
     auto d=step52(g,n,i,a);
     if(a!=base(a)){
      auto f=project52(old);
      auto ref=changes(f,n,i,base(a)=="miss",base(a)=="absent");
      for(int j=0;j<n;j++){
       B c=old.derived[j]&old.longer[j];
       confirm+=countB(i[j]&c&~g.derived[j]);
       repeat+=countB(i[j]&old.g[j]&~(old.derived[j]|old.longer[j])&g.longer[j]);
       shield+=countB(ref.demote[j]&~c);
       assert(d.demote[j]==(ref.demote[j]&c));
       assert(d.promote[j]==ref.promote[j]);
       assert(!(g.derived[j]&~g.g[j]));
      }
     }
     up+=size51(d.promote);down+=size51(d.demote);
    }
    wait51(g,a);Probe p(g,a,z,&raw);auto l=g.longer;
    o<<a<<','<<z.id()<<','<<p.clean<<','<<p.xy<<','<<p.added<<','<<p.contrast<<','<<p.masks<<','<<up<<','<<down<<','<<confirm<<','<<repeat<<','<<shield<<','<<countB(l[1]&16)+countB(l[2]&8)<<','<<countB(l[1]&8)+countB(l[2]&16)<<','<<countB(l[1]&96)+countB(l[2]&96)<<'\n';
   }
  }while(next_permutation(order.begin(),order.end()));
 }
}
