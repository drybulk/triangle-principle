#include "test.hpp"
struct Act{int t,b,c;bool plus;};
int main(){
 ofstream out("case.csv"),sameState("collision.csv");
 out<<"arm,order,tick,b,c,type,keptByI,without,clean,needed128,neededAll\n";
 sameState<<"arm,scene,tick,src,dst,effect,up,down,original,removed\n";
 int checked=0;
 for(string a:{"cue","miss","absent"}){
  Order order={0,1,2,3};
  do{
   Case z{a=="miss"?"early":a=="cue"?"locked":"none",1,a=="miss"?9:5,4,order};
   Tape t=z.tape();State s;B prev=0;
   for(B now:t){step51(s,n,edges(prev,now,false),a);prev=now;}
   wait51(s,a);
   if(!Probe(s,a,z).clean)continue;
   vector<Act> events;
   auto replay=[&](int index){
    State v;B previous=0;int applied=0,kept=-1;
    for(int j=0;j<(int)t.size();j++){
     auto i=edges(previous,t[j],false);previous=t[j];
     auto d=boundary(v,n,i,a);
     if(index<0){
      for(int b=0;b<n;b++)for(bool up:{true,false})EACH(c,up?d.promote[b]:d.demote[b])
       events.push_back({j,b,int(c),up});
     }else if(events[index].t==j){
      auto [tick,b,c,plus]=events[index];
      auto only=boundary(v,n,i,a+"I");
      kept=bool((plus?only.promote:only.demote)[b]&bit(c));
      auto& row=(plus?d.promote:d.demote)[b];
      assert(row&bit(c));row&=~bit(c);applied++;
     }
     commit51(v,n,i,d);
    }
    if(index<0)return;
    assert(applied==1);checked++;
    auto h=v;wait51(h,a);Probe p(h,a,z);
    map<string,int> seen;int j=0;
    while(seen.emplace(key(v.g),j).second){step51(v,n,{},a);j++;assert(j<200000);}
    int period=j-seen.at(key(v.g));bool all=true;
    for(int k=0;k<period;k++){all&=Probe(v,a,z).clean;step51(v,n,{},a);}
    auto [tick,b,c,plus]=events[index];
    out<<a<<",s";for(int d:order)out<<d;
    out<<','<<tick<<','<<b<<','<<c<<','<<(plus?"up":"down")<<','<<kept<<','<<p.masks<<','<<p.clean<<','<<!p.clean<<','<<!all<<'\n';
   };
   replay(-1);for(int j=0;j<(int)events.size();j++)replay(j);
  }while(next_permutation(order.begin(),order.end()));
 }
 assert(checked==196);
 // Delete just one observed edge from a write that would otherwise leave
 // precisely the same full 050 state, keeping all subsequent inputs fixed.
 for(string a:{"cueI","missI","absentI"}){
 int trials=0,changed=0;
 for(string noise:{"early","locked","none"})for(int lag:{0,1,2})for(int gap:{5,9,17})for(int laps:{1,4}){
  Order order={0,1,2,3};
  do{
   Case z{noise,lag,gap,laps,order};Tape t=z.tape();State s;B prev=0;
   for(int j=0;j<(int)t.size();j++){
    auto i=edges(prev,t[j],false);prev=t[j];
    State before=s;step51(s,n,i,a);
    if(j+1==int(t.size()))continue;
    auto next=edges(prev,t[j+1],false);
    if(next==R{})continue;
    for(int u=0;u<n;u++)EACH(v,i[u]){
     R alt=i;alt[u]&=~bit(v);State h=before;step51(h,n,alt,a);
     if(!same(s.g,h.g))continue;
     trials++;
     State ref=s;auto d=step51(ref,n,next,a),e=step51(h,n,next,a);
     if(same(ref.g,h.g))continue;
     changed++;
     for(int k=j+2;k<(int)t.size();k++){
      auto x=edges(t[k-1],t[k],false);step51(ref,n,x,a);step51(h,n,x,a);
     }
     wait51(ref,a);wait51(h,a);
     Probe p(ref,a,z),q(h,a,z);
     sameState<<a<<','<<noise<<'-'<<lag<<'-'<<gap<<'-'<<laps<<'-';for(int x:order)sameState<<x;
     sameState<<','<<j<<','<<u<<','<<v<<','<<(p.masks!=q.masks)<<','<<dist(d.promote,e.promote)<<','<<dist(d.demote,e.demote)<<','<<p.masks<<','<<q.masks<<'\n';
    }
   }
  }while(next_permutation(order.begin(),order.end()));
 }
 cout<<a<<" same "<<trials<<" next different "<<changed<<'\n';
 }
}
