#include "fold.hpp"
struct Row {long n=0,h=0,full=0,all=0,frames=0,refs=0,whole=0,release=0;double one=0,equal=0,ref=0; Stats stats;};
int main(){
 int song,rate,n,t,num=0;
 cout<<"song,k,lap,n,h,one,equal,ref,full,full48,frames,external,total,born,reuse,blocked,ambiguous,up,down,peak,release\n"<<setprecision(14);
 const string law="missConfirm";
 while(cin>>song>>rate>>n>>t){
  string s;for(int u=0;u<n;u++)cin>>s;
  vector<Rows> inputs(t);vector<B> src(t);
  for(int l=0;l<t;l++){int z;cin>>z;while(z--){int j;cin>>j;inputs[l][j/n]|=bit(j%n);}cin>>src[l];}
  if(rate!=4)continue;
  num++;G state[3];
  for(int lap=1;lap<=3;lap++){
   B prev=0;Row r[3];
   for(int l=0;l<t;l++){
    int ref=0;double prec=0;
    for(int k=0;k<3;k++){
     auto &g=state[k];auto &z=r[k];auto &i=inputs[l];
     if(i!=Rows{}){
      int x=0,y=0;EACH(u,prev){x+=pc(g.g[u]&mask(n));y+=pc(g.g[u]&i[u]);}
      double p=x?double(y)/x:0;
      if(!k){ref=x;prec=p;}
      z.n+=x;z.h+=y;z.one+=p;z.equal+=min(x,ref)*p;z.ref+=min(x,ref)*prec;
     }
     auto was=used(g,48);
     Core{n,7,k,law}.tick(g,i,&z.stats);
     z.release+=pc(was&~used(g,48)&~mask(n));int a=0,b=0;
     for(int u=0;u<48;u++){if(u<n)a+=pc(g.g[u]&mask(n));b+=pc(g.g[u]);}
     z.full+=a==n*(n-1);z.all+=b==48*47;z.frames++;z.refs+=a;z.whole+=b;
    }
    if(src[l])prev=src[l];
   }
   for(int k=0;k<3;k++){
    auto &z=r[k];auto &a=z.stats;
    cout<<song<<','<<k<<','<<lap<<','<<z.n<<','<<z.h<<','<<z.one<<','<<z.equal<<','<<z.ref<<','<<z.full<<','<<z.all<<','<<z.frames<<','<<z.refs<<','<<z.whole<<','<<a.born<<','<<a.reuse<<','<<a.busy<<','<<a.multi<<','<<a.up<<','<<a.down<<','<<a.peak<<','<<z.release<<'\n';
   }
  }
 }
 assert(num==60);
}
