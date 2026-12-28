// Change only the credit mask at one sensory write, then restore the original law.
#include "policy.hpp"
#include <fstream>
#include <sstream>
#include <cassert>
#include <cstring>
using namespace std;
R input(B x){R i{};i[0]=x;EACH(j,x)i[j]=1;return i;}
int main(){
 ifstream src("../054/tier/raw/missConfirm-5.csv");string line;getline(src,line);
 Graph g,cut,local,all;ofstream o("single.csv");
 o<<"t,phase,originalC,localC,localQuiet,cutC,fullC,localSame,cutSame\n";
 for(int t=0;t<36000;t++){
   assert(getline(src,line));stringstream ss(line);string v[17];for(auto&x:v)assert(getline(ss,x,','));
   for(int h=0;h<2;h++){
    auto i=input(h?bit(stoi(v[16])):stoull(v[14]));
    bool at=t==35802&&!h;
    if(at)local=cut=g;
    step52(g,39,i,"missConfirm");
    step56(all,39,i,"missConfirm");
    if(t<35802)continue;
    auto d=step56(local,39,i,"missConfirm",at);
    if(at){
      assert(d.promote[2]&64);
      auto flat=project52(cut);
      auto y=changes(flat,39,i,true,false);
      assert(!(y.promote[2]&64));
      // Only add the single 2->6 promotion. Validate against full local toggle.
      y.promote[2]|=64;
      R kept{};
      for(int j=0;j<39;j++){
        B c=cut.derived[j]&cut.longer[j];
        y.demote[j]&=c;kept[j]=(c&~y.demote[j]&~i[j])|y.promote[j];
      }
      apply49(flat,39,i,y.promote);
      for(int j=0;j<39;j++){
        flat.longer[j]&=~y.demote[j];flat.derived[j]|=kept[j]|y.demote[j];
        EACH(k,y.demote[j])flat.life[j][k]=4;
      }
      cut=flat;
    }else step52(cut,39,i,"missConfirm");
    auto c=[](const Graph&x){return !!(x.longer[2]&x.derived[2]&64);};
    o<<t<<','<<h<<','<<c(g)<<','<<c(local)<<','<<(c(local)&&!(local.f[2]&64))<<','<<c(cut)<<','<<c(all)<<','<<!memcmp(&local,&g,sizeof g)<<','<<!memcmp(&cut,&g,sizeof g)<<'\n';
   }
 }
}
