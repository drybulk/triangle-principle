// Compile separately. Recheck long cycles and interventions from the same score.
#define main simulation
#include "clock.cpp"
#undef main

pair<bitset<N>,bitset<N>> projection(const Engine& a){
  bitset<N> g,f;
  for(int i=0;i<a.n*a.n;i++){g[i]=a.death[i]!=0;f[i]=a.alarm[i]!=0;}
  return {g,f};
}
int main(){
  int id,n,rule,k,protect,seed,m;string name;double horizon;
  while(cin>>id>>n>>rule>>k>>protect>>name>>seed>>horizon>>m){
    Input in;
    while(m--){
      double t;int l;cin>>t>>l;auto&v=in[t];
      while(l--){int a,b;cin>>a>>b;v.push_back(a*n+b);}
    }
    Engine a{};a.n=n;a.k=k;a.rule=rule;a.protect=protect;
    if(name=="whole")a.reset("exp",seed);
    a.score(in);
    double end=a.t;
    cout<<id<<","<<rule<<","<<k<<","<<protect<<","<<name<<","<<seed<<",";
    if(name=="local"||name=="sync"){
      a.reset(name,seed);
      auto [p,span,w]=a.cycle(end+horizon);
      assert(w>2);
      auto initial=projection(a);
      int changes=0,offset=0;
      string key=a.state(a.next());
      double t=a.next();
      while(a.next()<t+span){
        a.step(a.next());
        changes+=projection(a)!=initial;
        offset++;
      }
      assert(a.next()==t+span&&a.state(a.next())==key);
      cout<<p<<","<<span<<","<<w<<","<<changes<<","<<offset<<"\n";
    }else{
      if(name=="off"){a.protect=0;a.reset("sync",seed);}
      if(name=="whole"){a.births=a.blocked=0;a.dead=a.nf?0:end;}
      if(name=="split"){
        a.reset("local",seed);a.clock="sync";
      }
      int g=a.ng,f=a.nf;
      while(a.next()<=end+horizon)a.step(a.next());
      cout<<g<<","<<f<<","<<a.ng<<","<<a.nf<<","<<a.blocked<<"\n";
    }
  }
}
