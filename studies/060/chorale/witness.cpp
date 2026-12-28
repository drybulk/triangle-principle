#include <bits/stdc++.h>
#include "../policy.hpp"
using namespace std;
// q=0, b=1, c=2, d=3. Each graph starts empty.
string state(const Graph &g,int a,int b){
 B v=bit(b);if(!(g.g[a]&v))return "-";
 bool d=g.derived[a]&v,l=g.longer[a]&v;
 return string(1,d?(l?'C':'D'):(l?'L':'O'))+(g.f[a]&v?"1":"0");
}
int main(){
 cout<<"case,mode,t,qb,bd,dc,bc,qd,qc,cq,bq,viaNext\n";
 for(int s=0;s<3;s++){
  vector<R> tape(5);tape[0][3]=bit(2);tape[1][1]=bit(3);
  tape[2][1]=bit(3);
  tape[s==1?2:3][0]=bit(1);
  if(s==2){tape[1]={};tape[0][2]=bit(0);}
  for(int mode:{0,2,6,7}){
   Graph g;
   for(int t=0;t<5;t++){
    step60(g,4,tape[t],"missConfirm",mode);
    int via=0;
    EACH(b,g.g[0])if(g.g[b]&bit(2))if(bool(g.f[0]&bit(b))!=bool(g.f[b]&bit(2)))via|=1<<b;
    cout<<s<<','<<mode<<','<<t;
    for(auto [a,b]:{pair{0,1},pair{1,3},pair{3,2},pair{1,2},pair{0,3},pair{0,2},pair{2,0},pair{1,0}})cout<<','<<state(g,a,b);
    cout<<','<<via<<'\n';
    if(s==2&&t==4){
     assert(bool(g.g[0]&bit(2))==(mode==7));
     assert(bool(g.g[1]&bit(0))==(mode!=7));
    }
    if(t==3){
     assert(bool(g.g[0]&bit(2))==(s==1&&mode==7));
     bool open=s==0?(mode==2||mode==6||mode==7):s==1?(mode!=2):mode==7;
     assert(via==(open?2:0));
    }
   }
  }
 }
}
