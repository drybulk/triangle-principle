#include "policy.hpp"
#include <bits/stdc++.h>
using namespace std;
int pc(B x){return __builtin_popcountll(x);}
struct Score{long full=0,up=0,down=0,used=0,ticks=0;double peak=0,one=0,eq=0,ref=0;};
int main(){
 int id,rate,n,T,songs=0;
 cout<<setprecision(14)<<"song,lap,arm,mode,clock,one,full,peak,up,down,used,eq,ref,ticks\n";
 while(cin>>id>>rate>>n>>T){
  string label;for(int j=0;j<n;j++)cin>>label;
  vector<R> tape(T);vector<B> src(T);
  for(int t=0;t<T;t++){
   int k;cin>>k;while(k--){int e;cin>>e;tape[t][e/n]|=bit(e%n);}cin>>src[t];
  }
  if(rate!=4)continue;
  ++songs;
  for(string arm:{"cueConfirm","missConfirm","absentConfirm"}){
   Graph gs[7][9]{},ref;
   for(int lap=1;lap<=3;lap++){
    B prev=0;Score rows[7][9]{};
    for(int t=0;t<T;t++){
     auto &i=tape[t];
     auto score=[&](Graph&g){
      int h=0,m=0;EACH(a,prev){m+=pc(g.g[a]);h+=pc(g.g[a]&i[a]);}
      return pair<int,double>(m,m?double(h)/m:0.);
     };
     auto [base,r]=score(ref);
     step52(ref,n,i,arm);
     for(int mode=0;mode<7;mode++)for(int c:{0,1,5,7,8}){
      auto &g=gs[mode][c];auto &s=rows[mode][c];
      if(i!=R{}){auto [m,p]=score(g);s.one+=p;s.eq+=min(m,base)*p;s.ref+=min(m,base)*r;}
      auto d=step59(g,n,i,arm,c,mode,&s.used);int z=0;
      if(!mode&&!c)assert(!memcmp(&g,&ref,sizeof g));
      for(int a=0;a<n;a++){z+=pc(g.g[a]);s.up+=pc(d.promote[a]);s.down+=pc(d.demote[a]);}
      s.full+=z==n*(n-1);s.peak=max(s.peak,double(z)/(n*(n-1)));s.ticks++;
     }
     if(src[t])prev=src[t];
    }
    for(int mode=0;mode<7;mode++)for(int c:{0,1,5,7,8}){
     auto &s=rows[mode][c];
     cout<<id<<','<<lap<<','<<arm<<','<<mode<<','<<c<<','<<s.one<<','<<s.full<<','<<s.peak<<','<<s.up<<','<<s.down<<','<<s.used<<','<<s.eq<<','<<s.ref<<','<<s.ticks<<'\n';
    }
   }
  }
 }
 assert(songs==60);
}
