#define main old34
#include "../034/engine.cpp"
#undef main
using W=array<B,4096>;
struct Snap{
 R y,g,f,c,rev,p,l,r,used;
 W w{};
};
int hit(const R& x,const R& y){
 int n=0;for(int a=1;a<64;a++)n+=pc(x[a]&y[a]);return n;
}
template<class T>double dist(const T&a,const T&b){
 int x=0,u=0;for(size_t i=0;i<a.size();i++){x+=pc(a[i]^b[i]);u+=pc(a[i]|b[i]);}
 return u?double(x)/u:0;
}
Snap snap(const State& e,const State& copy,const State& prev,const R& obs,int mode){
 Snap s{};s.y=obs;s.g=e.g;s.f=e.f;s.c=copy.g;
 for(int a=1;a<64;a++){
    for(B m=s.c[a];m;m&=m-1)s.rev[lo(m)]|=bit(a);
    for(B m=mode==1?prev.f[a]:prev.g[a];m;m&=m-1){
       int b=lo(m);
       B z=(mode==1?prev.g[b]:(prev.f[a]&bit(b))?prev.g[b]^prev.f[b]:prev.f[b])&~bit(a);
       if(!z)continue;
       s.w[64*a+b]=z;s.l[a]|=bit(b);s.r[b]|=z;s.p[a]|=z;
    }
 }
 for(int a=1;a<64;a++)s.used[a]=s.l[a]|s.r[a];
 return s;
}
#ifndef main_aux
int main(){
 ofstream out("details.csv");out<<setprecision(11);
 out<<"song,t,u,mode,pass,same,exact,recent,far,dW,dG,dF,dCopy,dP,dUsed";
 for(string n:{"P","L","R","U","G","F","Copy","Rev"})out<<","<<n<<"own,"<<n<<"cross";
 out<<"\n";
 for(int id=1;id<=60;id++){
    int n;cin>>n;vector<R> v(n+1);
    for(int t=1;t<=n;t++){
        int j;cin>>j;while(j--){int a,b;cin>>a>>b;v[t][a]|=bit(b);}
    }
    int k;cin>>k;vector<array<int,6>> pairs(k);
    for(auto &r:pairs)for(int& i:r)cin>>i;
    for(int mode=1;mode<=3;mode++){
      State e,copy,prev;
      for(int pass=1;pass<=3;pass++){
        map<int,Snap> slots;
        for(int t=1;t<=n;t++){
          if(v[t]!=R{})slots[t]=snap(e,copy,prev,v[t],mode);
          prev=e;e.step(v[t],mode);copy.step(v[t],0);
        }
        for(auto [t,u,same,exact,recent,far]:pairs){
            const Snap& a=slots.at(t);const Snap& b=slots.at(u);
            out<<id<<','<<t<<','<<u<<','<<mode<<','<<pass<<','<<same<<','<<exact<<','<<recent<<','<<far;
            for(auto d:{dist(a.w,b.w),dist(a.g,b.g),dist(a.f,b.f),dist(a.c,b.c),dist(a.p,b.p),dist(a.used,b.used)})out<<','<<d;
            for(auto x:{&Snap::p,&Snap::l,&Snap::r,&Snap::used,&Snap::g,&Snap::f,&Snap::c,&Snap::rev}){
                out<<','<<hit(a.*x,a.y)+hit(b.*x,b.y)<<','<<hit(a.*x,b.y)+hit(b.*x,a.y);
            }
            out<<'\n';
        }
      }
    }
 }
}
#endif
