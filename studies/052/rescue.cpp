#include "test.hpp"
// Evaluation only. Branch on allowing one protected transition in a pre-state.
ofstream out("rescue.csv");
Case z{"early",1,9,4,{0,1,2,3}};
vector<R> obs;
int pass=0;
void run(Graph g,int j,int left,string cuts){
 for(;j<(int)obs.size();j++){
  if(left){
   auto d=changes(project52(g),n,obs[j],true,false);
   vector<pair<int,int>> v;
   for(int b=0;b<n;b++)EACH(c,d.demote[b]&~g.derived[b])v.emplace_back(b,c);
   for(unsigned m=1;m<(1u<<v.size());m++){
    if(__builtin_popcount(m)>left)continue;
    Graph h=g;string path=cuts;
    EACH(k,m){
     auto [b,c]=v[k];h.derived[b]|=bit(c);
     path+=to_string(j)+"_"+to_string(b)+to_string(c)+";";
    }
    step52(h,n,obs[j],"missC");
    run(h,j+1,left-__builtin_popcount(m),path);
   }
  }
  step52(g,n,obs[j],"missC");
 }
 if(left)return;
 wait51(g,"missC");Probe p(g,"missC",z);
 out<<cuts<<','<<p.masks<<','<<p.clean<<'\n';pass+=p.clean;
}
int main(){
 out<<"cuts,masks,clean\n";
 B prev=0;for(B x:z.tape()){obs.push_back(edges(prev,x,false));prev=x;}
 for(int k=1;k<=5&&!pass;k++)run({},0,k,"");
}
