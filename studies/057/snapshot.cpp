// Frozen pin state. One write, then discard the copy, no new trajectory.
#include "policy.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
using namespace std;
R pulse(B x){R i{};i[0]=x;EACH(k,x)i[k]=1;return i;}
int main(){
 ifstream src("../054/tier/raw/pin-4.csv");string line;getline(src,line);
 Graph g[4]{};
 cout<<"clock,arm,action,ageLeft,firstF,secondF,promote45,storedC45,quietC45,active45,readPlusMask\n";
 for(int t=0;t<=14785;t++){
   assert(getline(src,line));stringstream ss(line);string v[17];for(auto&x:v)assert(getline(ss,x,','));
   B m=stoull(v[14]);
   for(int k=0;k<4;k++){
     if(t==14785){
       assert(m&32);
       for(string arm:{"pin","cueConfirm","missConfirm","absentConfirm"}){
         Graph h=g[k];auto d=step57(h,39,pulse(m),arm,k);
         B c=h.derived[4]&h.longer[4]&32;
         int mask=0;for(int a=1;a<=4;a++)if(h.g[a]&~h.f[a]&32)mask|=1<<(a-1);
         cout<<k<<','<<arm<<",4,"<<int(g[k].life[4][5])<<','<<!!(g[k].f[0]&16)<<','<<!!(g[k].f[4]&32)<<','<<!!(d.promote[4]&32)<<','<<!!c<<','<<!!(c&~h.f[4])<<','<<!!(h.f[4]&32)<<','<<mask<<'\n';
       }
     }
     step57(g[k],39,pulse(m),"pin",k);
     step57(g[k],39,pulse(bit(stoi(v[16]))),"pin",k);
   }
 }
}
