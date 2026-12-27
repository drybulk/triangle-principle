#include "test.hpp"
int main(){
 ofstream raw("perbg.csv"),o("runs.csv");
 string head="arm,noise,lag,interval,laps,order";
 raw<<head<<",bg,clean,xy,added,contrast\n";
 o<<head<<",clean,xy,added,contrast,masks,up,down,upChange,downChange,wrong,good,background\n";
 for(string noise:{"none","early","locked","common"})for(int lag:{0,1,2})for(int gap:{5,9,17})for(int laps:{1,4}){
  Order order{0,1,2,3};
  do{
   Case z{noise,lag,gap,laps,order};auto t=z.tape();
   for(string a:arms){
    State s;B prev=0;int up=0,down=0,cu=0,cd=0;
    for(B now:t){
      R i=edges(prev,now,false);prev=now;
      State ctrl=s;auto old=s.g;
      auto std50=changes(s.g,n,i,base(a)=="miss",base(a)=="absent");
      step50(old,n,i,base(a));
      step51(ctrl,n,i,base(a));assert(same(ctrl.g,old));
      auto d=step51(s,n,i,a);
      up+=size51(d.promote);down+=size51(d.demote);
      cu+=dist(d.promote,std50.promote);cd+=dist(d.demote,std50.demote);
      for(int j=0;j<n;j++)assert(!(s.ext[j]&~s.g.f[j]));
      if(d.promote==std50.promote&&d.demote==std50.demote)assert(same(s.g,old));
    }
    wait51(s,a);Probe p(s,a,z,&raw);auto l=s.g.longer;
    o<<a<<','<<z.id()<<','<<p.clean<<','<<p.xy<<','<<p.added<<','<<p.contrast<<','<<p.masks<<','<<up<<','<<down<<','<<cu<<','<<cd<<','<<countB(l[1]&16)+countB(l[2]&8)<<','<<countB(l[1]&8)+countB(l[2]&16)<<','<<countB(l[1]&96)+countB(l[2]&96)<<'\n';
   }
  }while(next_permutation(order.begin(),order.end()));
 }
}
