#include "../061/audit.hpp"
int main(){
 cout<<"mode,t,action,nextInput,read,pivotal,uniqueGF\n";
 for(int m:{5,7}){
   int start=m==5?21582:14785;
   auto xs=load("../061/raw/M"+to_string(m)+"missConfirmON-"+(m==5?"3":"4")+".csv");
   Graph g;set<string> keys;
   for(int t=0;t<=start+3;t++){
      auto [x,a,j]=xs[t];
      stepG(g,x,m,"missConfirm");auto v=vote(g,j),u=vote(g,j,true);
      bool c=has(g),r=openC(g);assert(a==v.pick);
      stepG(g,bit(a),m,"missConfirm");
      if(!c)continue;
      string k((char*)&g.g,sizeof(R));k.append((char*)&g.f,sizeof(R));
      assert(keys.insert(k).second);
      cout<<m<<','<<t<<','<<a<<','<<xs[t+1].x<<','<<r<<','<<(v.pick!=u.pick)<<",1\n";
   }
   assert(keys.size()==(m==5?1:3));
 }
}
