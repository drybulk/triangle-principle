#include <iostream>
// Historical audit only. Never supplies a state to the clock comparison.
#include "../056/policy.hpp"
#include <fstream>
#include <sstream>
#include <cassert>
using namespace std;
int main(){
 cout<<"arm,seed,t,previous,gap,stored,active,births,deaths,lastBirthH,lastExpiryH\n";
 for(string a:{"pin","cueConfirm","missConfirm","absentConfirm"})for(int s:{3,4}){
  ifstream in("../054/tier/raw/"+a+"-"+to_string(s)+".csv");
  Graph g;string ln;getline(in,ln);
  int last=-1,b=-1,e=-1,nb=0,ne=0;
  for(int t=0;t<22000;t++){
   assert(getline(in,ln));stringstream f(ln);string v[17];for(auto&x:v)assert(getline(f,x,','));
   B mask=stoull(v[14]);
   if(mask&32){
    cout<<a<<','<<s<<','<<t<<','<<last<<','<<(last<0?-1:t-last)<<','<<!!(g.g[4]&32)<<','<<!!(g.f[4]&32)<<','<<nb<<','<<ne<<','<<b<<','<<e<<'\n';
    last=t;
   }
   for(int h:{0,1}){
    B x=h?bit(stoi(v[16])):mask;R i{};i[0]=x;EACH(j,x)i[j]=1;
    bool before=g.g[4]&32;int ttl=g.life[4][5];
    stepBoth56(g,39,i,a);
    if(before&&!(g.g[4]&32)){assert(ttl==1);ne++;e=t*2+h;}
    if(!before&&(g.g[4]&32)){nb++;b=t*2+h;}
   }
  }
 }
}
