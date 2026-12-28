#include "policy.hpp"
#include <bits/stdc++.h>
using namespace std;
int pc(B b){return __builtin_popcountll(b);}
struct Score{long full=0,n=0,h=0,filtered=0;double one=0,eq=0,ref=0;};
int main(){
 int id,rate,n,T,songs=0;
 cout<<setprecision(12)<<"song,arm,condition,candidates,hits,one,full,filtered,eq,ref\n";
 while(cin>>id>>rate>>n>>T){
  string label;for(int j=0;j<n;j++)cin>>label;
  vector<R> tape(T);vector<B> src(T);
  for(int t=0;t<T;t++){
   int l;cin>>l;while(l--){int e;cin>>e;tape[t][e/n]|=bit(e%n);}cin>>src[t];
  }
  if(rate!=4)continue;
  songs++;
  for(string arm:{"cueConfirm","missConfirm","absentConfirm"}){
   Graph g[3]{},match;
   Score z[3]{};
   for(int lap=1;lap<=3;lap++){
    B prev=0;
    for(int t=0;t<T;t++){
     auto&i=tape[t];B targets=0;
     for(int a=0;a<n;a++)targets|=i[a];
     int base=0;double p=0;
     for(int u=0;u<3;u++){
      auto &a=g[u];auto &s=z[u];
      if(lap==3&&i!=R{}){
       int h=0,m=0;
       EACH(b,prev){m+=pc(a.g[b]);h+=pc(a.g[b]&i[b]);}
       s.n+=m;s.h+=h;double q=m?double(h)/m:0;
       if(!u){base=m;p=q;}
       s.one+=q;s.eq+=q*min(m,base);s.ref+=p*min(m,base);
      }
      auto old=a;step52(a,n,i,arm);
      int total=0;
      for(int b=0;b<n;b++){
       total+=pc(a.g[b]);
       if(u==1?bool(targets&bit(b)):(u==2&&i[b])){
        auto drop=old.derived[b]&~old.longer[b]&a.f[b]&a.derived[b]&~a.longer[b];
        a.f[b]&=~drop;if(lap==3)s.filtered+=pc(drop);
       }
      }
      if(lap==3)s.full+=total==n*(n-1);
     }
     step59(match,n,i,arm,0,6);assert(!memcmp(&match,&g[1],sizeof match));
     if(src[t])prev=src[t];
    }
   }
   for(int u=0;u<3;u++){
    auto &s=z[u];cout<<id<<','<<arm<<','<<u<<','<<s.n<<','<<s.h<<','<<s.one<<','<<s.full<<','<<s.filtered<<','<<s.eq<<','<<s.ref<<'\n';
   }
  }
 }
 assert(songs==60);
}
