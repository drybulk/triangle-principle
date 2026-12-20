#define main simulation
#include "clock.cpp"
#undef main
int main(int argc,char**argv){
  int id,n,rule,k,protect,seed,m;string name;double horizon;
  while(cin>>id>>n>>rule>>k>>protect>>name>>seed>>horizon>>m){
    Input in;
    while(m--){
      double t;int l;cin>>t>>l;auto&v=in[t];
      while(l--){int a,b;cin>>a>>b;v.push_back(a*n+b);}
    }
    Engine a{};a.n=n;a.k=k;a.rule=rule;a.protect=protect;
    a.score(in);a.reset(name,seed);
    double end=a.t;
    auto [p,span,w]=a.cycle(end+horizon);
    assert(w>2);
    if(argc>1){
      auto before=a; a.shortcut=atoi(argv[1]);assert(a.alarm[a.shortcut]&&before.delay(a.shortcut)==1.25);
      auto [q,length,v]=a.cycle(a.t+128);
      for(int e=0;e<n*n;e++)assert(bool(before.death[e])==bool(a.death[e]));
      assert(before.births==a.births);
      cout<<"after "<<q<<" "<<length<<" "<<v<<" "<<a.ng<<"\n"; continue;
    }
    double start=a.next();
    cout<<id<<" "<<seed<<" "<<start-end<<" "<<span<<"\n";
    for(double t=start;t<start+span;t+=.25){
      Batch ws;
      if(a.next()==t)ws=a.step(t,{},true);
      cout<<t-start;
      for(int e=0;e<n*n;e++)if(a.death[e])cout<<" "<<e<<"/"<<bool(a.alarm[e]);
      cout<<" :";
      for(int x:ws)cout<<" "<<x;
      cout<<"\n";
    }
  }
}
