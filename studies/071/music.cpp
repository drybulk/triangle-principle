#include "core.hpp"
struct Row {long next=0,peak=0,n=0,h=0,full=0,all=0,frames=0,refs=0,whole=0,release=0;double one=0,equal=0,ref=0; Count stats;};
int main(int argc,char**){
 bool compact=argc>1;
 int song,rate,n,t,num=0;
 cout<<"song,k,lap,n,h,one,equal,ref,full,full48,frames,external,total,recruit,fire,learn,readC,up,down,peak,release,next\n"<<setprecision(14);
 const string law="missConfirm",suff="sufficient";
 while(cin>>song>>rate>>n>>t){
  string s;for(int u=0;u<n;u++)cin>>s;
  vector<Rows> inputs(t);vector<B> src(t);
  for(int l=0;l<t;l++){int z;cin>>z;while(z--){int j;cin>>j;inputs[l][j/n]|=bit(j%n);}cin>>src[l];}
  if(rate!=4)continue;
  num++;G state[10];
  for(int lap=1;lap<=3;lap++){
   B prev=0;Row r[10];
   for(int l=0;l<t;l++){
    if(compact&&inputs[l]==Rows{}){if(src[l])prev=src[l];continue;}
    int ref=0;double prec=0;
    for(int k=0;k<10;k++){
     auto &g=state[k];auto &z=r[k];auto &i=inputs[l];
     if(i!=Rows{}){
      int x=0,y=0;EACH(u,prev){x+=pc(g.g[u]&mask(n));y+=pc(g.g[u]&i[u]);}
      double p=x?double(y)/x:0;
      if(!k){ref=x;prec=p;}
      z.n+=x;z.h+=y;z.one+=p;z.equal+=min(x,ref)*p;z.ref+=min(x,ref)*prec;
     }
     for(int h=0;h<n;h++)if(i[h])z.next+=pc(g.f[h]&~mask(n));
     auto was=used(g,48);
     Kernel{n,7,k?suff:law,array<int,10>{0,0,1,1,4,5,7,5,5,5}[k],array<int,10>{0,0,0,1,1,1,1,0,2,3}[k]}.tick(g,i,k>0,z.stats);
     z.peak=max(z.peak,long(pc(used(g,48)&~mask(n))));z.release+=pc(was&~used(g,48)&~mask(n));int a=0,b=0;
     for(int u=0;u<48;u++){if(u<n)a+=pc(g.g[u]&mask(n));b+=pc(g.g[u]);}
     z.full+=a==n*(n-1);z.all+=b==48*47;z.frames++;z.refs+=a;z.whole+=b;
    }
    if(!compact)for(int k=1;k<=1;k++)for(int u=0;u<n;u++){
     assert((state[k].g[u]&mask(n))==state[0].g[u]);
     assert((state[k].f[u]&mask(n))==state[0].f[u]);
    }
    if(src[l])prev=src[l];
   }
   for(int k=0;k<10;k++){
    auto &z=r[k];auto &a=z.stats;
    cout<<song<<','<<k<<','<<lap<<','<<z.n<<','<<z.h<<','<<z.one<<','<<z.equal<<','<<z.ref<<','<<z.full<<','<<z.all<<','<<z.frames<<','<<z.refs<<','<<z.whole<<','<<a.recruit<<','<<a.fire<<','<<a.learn<<','<<a.readC<<','<<a.up<<','<<a.down<<','<<z.peak<<','<<z.release<<','<<z.next<<'\n';
   }
  }
 }
 assert(num==60);
}
