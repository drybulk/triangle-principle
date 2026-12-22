#define main_aux
#include "score35.cpp"
struct Counts{
 int n=0,same=0;
 double d=0,now=0,rev=0,copy=0,earlier=0,later=0;
 void add(const Snap&a,const Snap&b,const R& ay,const R& by,const R& p,const R& q){
   n++;same+=a.g==b.g;
   auto score=[&](const R& v){return hit(v,ay)-hit(v,by);};
   d+=score(a.p)-score(b.p);now+=score(p)-score(q);
   copy+=score(a.c)-score(b.c);rev+=score(a.rev)-score(b.rev);
   earlier+=score(a.p);later-=score(b.p);
 }
};
R propose(const Snap& a,int mode){
 R ans{};
 for(int i=1;i<64;i++)for(B z=mode==1?a.f[i]:a.g[i];z;z&=z-1){
    int j=lo(z);ans[i]|=(mode==1?a.g[j]:a.f[i]&bit(j)?a.g[j]^a.f[j]:a.f[j])&~bit(i);
 }
 return ans;
}
int main(){
 ofstream r("premise.csv");
 r<<"song,pass,group,n,R,reverse,sourceOnly,leftover,commonG,inF,notInF,intersect,missing\n";
 ofstream f("sensitivity.csv");
 f<<"mode,pass,group,n,sameG,D,now,reverse,copy,early,late\n";
 map<tuple<int,int,string>,Counts> rows;
 for(int id=1;id<=60;id++){
   int n;cin>>n;vector<R> v(n+1);vector<int> prev(n+1);
   int last=0;
   for(int t=1;t<=n;t++){
      int j;cin>>j;prev[t]=last;if(j)last=t;
      while(j--){int a,b;cin>>a>>b;v[t][a]|=bit(b);}
   }
   int k;cin>>k;vector<array<int,6>> pairs(k);
   for(auto &r:pairs)for(int& i:r)cin>>i;
   for(int m=1;m<=3;m++){
    State e,c,old;
    for(int pass=1;pass<=3;pass++){
      map<int,Snap> s;map<int,R> pred;
      for(int t=1;t<=n;t++){
        if(v[t]!=R{}){s[t]=snap(e,c,old,v[t],m);pred[t]=propose(s[t],m);}
        old=e;e.step(v[t],m);c.step(v[t],0);
      }
      map<string,array<int,10>> diag;
      for(auto [t,u,same,exact,recent,far]:pairs)if(!same){
        const auto &a=s[t],&b=s[u];
        auto add=[&](string key,const R& x,const R& y){rows[{m,pass,key}].add(a,b,x,y,pred[t],pred[u]);
           if(m!=3)return;
           auto& d=diag[key];d[0]++;
           for(auto z:{&a,&b}){
             const auto& other=z==&a?b:a;
             const auto& f0=s.at(z==&a?t:u);
             for(int i=1;i<64;i++)if(x[i]^y[i]){
              B b0=z->r[i],rev=z->rev[i],src=rev?~bit(i):0;
              B use[]={b0,rev,src,b0&~src,b0&other.g[i]&z->g[i],b0&f0.f[i],b0&~f0.f[i],b0&rev,b0&~rev};
              for(int j=0;j<9;j++)d[j+1]+=(z==&a?1:-1)*(pc(x[i]&use[j])-pc(y[i]&use[j]));
             }
           }};
        add("all",a.y,b.y);
        bool gap=t-prev[t]==u-prev[u];
        if(gap&&exact)add("exactGap",a.y,b.y);
        if(hit(a.y,a.y)==hit(b.y,b.y))add("equalSize",a.y,b.y);
        if(!(hit(a.y,b.g)-hit(a.y,a.g))&&!(hit(b.y,a.g)-hit(b.y,b.g)))add("GtieBoth",a.y,b.y);
        for(int i=1;i<64;i++){
          bool shared=false;
          for(int j=1;j<64;j++)if(v[prev[t]][j]&v[prev[u]][j]&bit(i))shared=true;
          if(!shared||pc(a.y[i])!=1||pc(b.y[i])!=1||a.y[i]==b.y[i])continue;
          R x{},y{};x[i]=a.y[i];y[i]=b.y[i];
          add("sharedSource",x,y);
          if(gap)add("sourceGap",x,y);
          if(gap&&exact)add("sourceExactGap",x,y);
        }
      }
      for(auto &[k,v0]:diag){
         r<<id<<','<<pass<<','<<k;
         for(auto x:v0)r<<','<<x;
         r<<'\n';
      }
    }
   }
 }
 for(auto &[key,x]:rows){
   auto [m,p,g]=key;
   f<<m<<','<<p<<','<<g<<','<<x.n<<','<<x.same<<','<<x.d<<','<<x.now<<','<<x.rev<<','<<x.copy<<','<<x.earlier<<','<<x.later<<'\n';
 }
}
