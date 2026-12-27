#include "test.hpp"
string lost(R p,R q){
 string r;
 for(int j=0;j<n;j++)EACH(k,p[j]&~q[j])r+=to_string(j)+to_string(k)+" ";
 if(r.size())r.pop_back();
 return r;
}
int main(){
 ofstream o("mask.csv"),d("events.csv");
 o<<"tick,a,b,lostNext,gainNext,lost27,lost28,lost37,up27,up28,down37,masks,clean\n";
 d<<"arm,tick,src,dst,transition\n";
 Case z{"early",1,9,4,{0,1,2,3}};
 vector<R> obs,p;B prev=0;for(B x:z.tape()){obs.push_back(edges(prev,x,false));prev=x;}
 for(string a:{"miss","missEntry","missConfirm","missC"}){
 Graph g;
 for(int j=0;j<int(obs.size());j++){
  if(a=="miss")p.push_back(g.infer(law));
  auto h=g;
  auto m=step52(g,n,obs[j],a);
  for(int b=0;b<n;b++){
   auto log=[&](B mask,string what){EACH(k,mask)d<<a<<','<<j<<','<<b<<','<<k<<','<<what<<'\n';};
   log(m.promote[b],"up");log(m.demote[b],"down");
   if(a!="miss"){
    log(changes(project52(h),n,obs[j],true,false).demote[b]&~m.demote[b],"protect");
    log(obs[j][b]&~h.derived[b]&h.g[b]&~h.longer[b]&g.longer[b],"repeat");
   }
  }
 }
 }
 for(int t=0;t<=37;t++)for(int u=0;u<n;u++)EACH(v,obs[t][u]){
  Graph g;string diff[4],gain;bool a=false,b=false,c=false;
  for(int j=0;j<int(obs.size());j++){
   auto q=g.infer(law);
   if(j==t+1){diff[0]=lost(p[j],q);gain=lost(q,p[j]);}
   if(j==27||j==28||j==37)diff[j==27?1:j==28?2:3]=lost(p[j],q);
   auto i=obs[j];if(t==j)i[u]&=~bit(v);
   auto m=step52(g,n,i,"miss");
   if(j==27)a=m.promote[3]&bit(2);
   if(j==28)b=m.promote[1]&bit(4);
   if(j==37)c=m.demote[3]&bit(2);
  }
  wait51(g,"miss");Probe h(g,"miss",z);
  o<<t<<','<<u<<','<<v<<','<<diff[0]<<','<<gain<<','<<diff[1]<<','<<diff[2]<<','<<diff[3]<<','<<a<<','<<b<<','<<c<<','<<h.masks<<','<<h.clean<<'\n';
 }
}
