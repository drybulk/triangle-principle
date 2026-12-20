// Keep one alarm per distinct (edge, time) and compare each transition.
#define ORBIT29
#include "events.cpp"
int main(){
 int id,n,rule,seed,target,only,m,pre,horizon;
 string name;
 while(cin>>id>>n>>rule>>seed>>target>>only>>name>>pre>>horizon>>m){
   Input in;
   while(m--){
     double t;int l;cin>>t>>l;auto&v=in[t];
     while(l--){int a,b;cin>>a>>b;v.push_back(a*n+b);}
   }
   Engine a{};a.n=n;a.k=8;a.rule=rule;a.protect=rule==3;
   a.score(in);a.reset(name,seed);
   World full(a,All,target,only),reduced=full;
   reduced.collapse=true;
   for(int j=0;j<horizon;j++){
     // G, remaining lifetimes and due masks determine W without multiplicities.
     full.tick(horizon);reduced.tick(horizon);
     assert(full.key()==reduced.key()&&full.births==reduced.births);
   }
   cout<<id<<","<<name<<","<<seed<<","<<horizon<<","<<full.births<<","<<full.high<<","<<reduced.high<<"\n";
 }
}
