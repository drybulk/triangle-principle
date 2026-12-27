#define STUDY_LIB
#include "../049/study.cpp"
#include "policy.hpp"

struct Cut{int t,b,c,a; bool up;};
struct Probe{
 int count=0;string masks;
 Probe(Graph g,const string &arm,const Case &z){
  assert(z.lag==1);
  for(B bg:z.noise=="early"?vector<B>{32,64}:vector<B>{0}){
   int v[3];
   for(int j=0;j<3;j++){
    Graph h=g;
    step50(h,n,edges(0,bg|(j?bit(j):0),false),arm);
    v[j]=(h.infer(law)[0]&S)>>3;
    if(masks.size())masks+="/";
    masks+=to_string(v[j]);
   }
   count+=(v[1]==1 && v[2]==2);
  }
 }
};
int main(){
 ofstream out("case.csv");
 out<<"arm,noise,lag,interval,laps,order,cut,tick,src,dst,witness,post128,idleUV,preperiod,period,passPhases\n";
 int nrow=0;
 for(string a:{"miss","cue","absent"}){
  Order ord={0,1,2,3};
  do{
   Case z{a=="miss"?"early":a=="cue"?"locked":"none",1,a=="miss"?9:5,4,ord};
   auto tape=z.tape();
   vector<Cut> cuts{{-1,-1,-1,-1,false}};
   auto replay=[&](Cut cut){
    Graph g;B prev=0;
    for(int t=0;t<(int)tape.size();t++){
     R i=edges(prev,tape[t],false);prev=tape[t];
     if(cut.t<0||cut.t==t){
      auto d=changes(g,n,i,a=="miss",a=="absent");
      if(cut.t<0){
       for(int b=0;b<n;b++)for(bool up:{false,true})EACH(c,up?d.promote[b]:d.demote[b]){
        int witness=0;
        for(int u=0;u<n;u++)if(i[u] && u!=int(c) && (g.g[u]&bit(b)) &&
            bool(g.f[u]&bit(b))==(up||a=="miss") && bool(i[u]&bit(c))==(up||a=="absent"))witness|=1<<u;
        assert(witness);cuts.push_back({t,b,int(c),witness,up});
       }
      }else{
       assert((cut.up?d.promote:d.demote)[cut.b]&bit(cut.c));
       Graph keep=g;
       step50(g,n,i,a);
       // Restore the fate of just this edge under baseline pin.
       step49(keep,n,i,"pin");
       B bitc=bit(cut.c);int b=cut.b;
       assert((g.longer[b]^keep.longer[b])&bitc);
       for(auto q:{&Graph::g,&Graph::f,&Graph::longer,&Graph::derived})(g.*q)[b]=((g.*q)[b]&~bitc)|((keep.*q)[b]&bitc);
       g.life[b][cut.c]=keep.life[b][cut.c];
       continue;
      }
     }
     step50(g,n,i,a);
    }
    return g;
   };
   int nb=a=="miss"?2:1;
   for(size_t j=0;j<cuts.size();j++){
    Cut c=cuts[j];Graph g=replay(c);
    Graph test=g;for(int k=0;k<128;k++)step50(test,n,{},a);
    Probe p(test,a,z);
    if(!j && p.count!=nb)break;
    if(!j)nrow++;
    map<string,int> seen;int t=0;
    while(seen.emplace(key(g),t).second){step50(g,n,{},a);t++;assert(t<200000);}
    int start=seen.at(key(g)),period=t-start,passed=0;
    for(int k=0;k<period;k++){passed+=Probe(g,a,z).count==nb;step50(g,n,{},a);}
    out<<a<<','<<z.id()<<','<<(!j?"base":c.up?"up":"down")<<','<<c.t<<','<<c.b<<','<<c.c<<','<<c.a<<','<<(p.count==nb)<<','<<p.masks<<','<<start<<','<<period<<','<<passed<<'\n';
   }
  }while(next_permutation(ord.begin(),ord.end()));
 }
 assert(nrow==16);
}
