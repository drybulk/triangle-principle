#include "policy.hpp"
#include <bits/stdc++.h>
using namespace std;
B pivots(const Graph&g,int a,int c){
 B ret=0;
 EACH(b,g.g[a])if((g.g[b]&bit(c))&&(bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(c))))ret|=bit(b);
 return ret;
}
R pulse(B x){R i{};i[0]=x;EACH(k,x)i[k]=1;return i;}
int main(){
 cout<<"tape,arm,history,t,contact,priority,old45,rawW45,active45,pivots,credited45\n";
 for(auto tape:{"cueConfirm-3","cueConfirm-4","missConfirm-4","absentConfirm-4","pin-4"}){
  ifstream f(string("../054/tier/raw/")+tape+".csv");
  string line;getline(f,line);bool prior=false;
  using K=pair<string,int>;
  map<K,Graph> states,before;
  for(int t=0;t<36000;t++){
   assert(getline(f,line));stringstream s(line);string v[17];for(auto &w:v)getline(s,w,',');
   B x=stoull(v[14]);int a=stoi(v[16]);
   for(string arm:{"cueConfirm","missConfirm","absentConfirm","pin"})for(int m:{0,5,6}){
    K k={arm,m};auto &g=states[k];
    if(prior&&(x&32)){
     for(int contact:{0,1})for(int priority:{0,1}){
      Graph h=g;
      // Hold all action-beat writes fixed except refiring of surviving old D.
      for(auto &row:h.life)for(auto&v:row)v&=127;
      int mode=contact?(priority?5:6):(priority?4:0);
      auto& pre=before[k];
      int old=bool(pre.g[4]&32);B raw=pivots(pre,4,5);
      auto p=pre.infer({39,8,4,true,World});
      for(int b:{0,4}){
       B surviving=pre.derived[b]&~pre.longer[b]&h.derived[b]&~h.longer[b];
       if(contact)h.f[b]&=~surviving;
       else h.f[b]|=p[b]&surviving;
       if(priority&&arm!="pin")h.life[b][4-b]|=128;
      }
      if(mode==m)assert(!memcmp(&h,&g,sizeof g));
      int active=bool(h.f[4]&32);B pp=pivots(h,0,5);
      auto d=step59(h,39,pulse(x),arm,0,mode);
      cout<<tape<<','<<arm<<','<<m<<','<<t<<','<<contact<<','<<priority<<','<<old<<','<<raw<<','<<active<<','<<pp<<','<<bool(d.promote[4]&32)<<'\n';
     }
    }
    step59(g,39,pulse(x),arm,0,m);
    before[k]=g;step59(g,39,pulse(bit(a)),arm,0,m);
   }
   if(prior&&(x&32))break;
   prior|=bool(x&32);
  }
 }
}
