#include "../061/audit.hpp"
#include "policy.hpp"
struct View{int s=0,h=0;double one()const{return s?double(h)/s:0.;}};
struct Row{long n=0,h=0,full=0,empty=0,first=0,down=0,up=0,changed=0;double one=0,budget=0,ref=0;};
int main(){
 cout<<setprecision(14)<<"song,lap,mode,k,candidates,hits,one,equal,ref,full,emptyDown,firstDown,down,up,changed\n";
 int id,r,n,T,num=0;
 while(cin>>id>>r>>n>>T){
  string s;for(int j=0;j<n;j++)cin>>s;
  vector<R>x(T);vector<B>src(T);
  for(int t=0;t<T;t++){int z;cin>>z;while(z--){int u;cin>>u;x[t][u/n]|=bit(u%n);}cin>>src[t];}
  if(r!=4)continue;
  num++;
  for(int m:{6,7}){
   Graph g[3]{};bool last=false;
   for(int lap=1;lap<=3;lap++){
    B prev=0;Row rows[3]{};
    for(int t=0;t<T;t++){
     bool seen=touches57(x[t],n);
     View v[3]{};
     for(int k=0;k<3;k++){
      auto &z=rows[k];auto &a=g[k];
      if(seen){
       EACH(b,prev){v[k].s+=pc(a.g[b]);v[k].h+=pc(a.g[b]&x[t][b]);}
       int b=min(v[k].s,v[0].s);
       z.n+=v[k].s;z.h+=v[k].h;z.one+=v[k].one();
       z.budget+=b*v[k].one();z.ref+=b*v[0].one();
      }
      auto q=a;
      if(k==2&&(lap!=1||t))assert(a.life[0][0]==!last);
      auto d=step64(a,n,x[t],"missConfirm",10*k+m);
      if(k)step64(q,n,x[t],"missConfirm",10*k+m,false);
      int size=0,down=0;
      for(int b=0;b<n;b++){size+=pc(a.g[b]);down+=pc(d.demote[b]);z.up+=pc(d.promote[b]);}
      z.full+=size==n*(n-1);z.down+=down;
      if(!seen){z.empty+=down;if(last)z.first+=down;}
      if(k){
       bool diff=memcmp(&q,&a,sizeof a);
       assert(diff==(!seen&&down>0));z.changed+=diff;
      }
     }
     last=seen;if(src[t])prev=src[t];
    }
    for(int k=0;k<3;k++){
     auto &z=rows[k];
     cout<<id<<','<<lap<<','<<m<<','<<k<<','<<z.n<<','<<z.h<<','<<z.one<<','<<z.budget<<','<<z.ref<<','<<z.full<<','<<z.empty<<','<<z.first<<','<<z.down<<','<<z.up<<','<<z.changed<<'\n';
    }
   }
  }
 }
 assert(num==60);
}
