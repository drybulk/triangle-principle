#include <bits/stdc++.h>
using namespace std;
using B=__uint128_t;
using R=array<B,96>;
B bit(int i){return B(1)<<i;}
int pc(B b){return __builtin_popcountll(b)+__builtin_popcountll(b>>64);}
int lo(B b){return (uint64_t)b?__builtin_ctzll(b):64+__builtin_ctzll(b>>64);}
int n,k,T,id; string world;
using Mask=vector<array<int,3>>;
struct Row{int t=0;R o{};array<Mask,8> ms;vector<pair<int,Mask>> opt;};
struct State{R p{};array<R,7> hist{};};
struct View{
 R h{},g{},f{},next{};int G=0,F=0,W=0,H=0,P=0,reads=0;
};
View tick(State& q,const Row& r,const Mask& m){
 View v;
 for(int a=0;a<n;a++){
  B h=q.p[a];for(int j=0;j<k-1;j++)h|=q.hist[j][a];
  v.h[a]=h;v.g[a]=h|r.o[a];v.f[a]=q.p[a]|r.o[a];
  v.G+=pc(v.g[a]);v.H+=pc(h);v.F+=pc(v.f[a]);v.P+=pc(q.p[a]);
 }
 for(int a=0;a<n;a++){
  B z=0;
  for(B u=v.f[a];u;u&=u-1){
   int b=lo(u);B c=v.g[b]&~bit(a);
   if(!m.empty())for(auto [x,y,l]:m)
    if(x==a&&y==b&&!(q.p[a]&bit(b))&&!(v.h[b]&bit(l)))c&=~bit(l);
   v.W+=pc(c);v.reads+=bool(c);z|=c;
  }
  v.next[a]=z;
 }
 q.p=v.next;
 for(int j=k-2;j>0;j--)q.hist[j]=q.hist[j-1];
 q.hist[0]=v.f;
 return v;
}
int sizeR(const R& x){int z=0;for(int a=0;a<n;a++)z+=pc(x[a]);return z;}
int born(const View& x,const View& prev,const Row& r){
 int z=0;for(int a=0;a<n;a++)z+=pc(x.g[a]&~(prev.g[a]|r.o[a]));return z;
}
bool sub(const R& x,const R& y){for(int a=0;a<n;a++)if(x[a]&~y[a])return false;return true;}
struct Stats{
 long long g=0,f=0,w=0,reads=0,birth=0,fg=0,ff=0,yg=0,yf=0,truth=0,obs=0,dw=0,dg=0,df=0,peak=0;
 int half=0,ninety=0,alive=0,g64=0,b64=0,w64=0,lastBirth=0;
 void add(int j,const Row& r,const View& v,const View& prev,const View& ref){
  int b=born(v,prev,r);
  if(j>=T){b64+=b;if(b)lastBirth=j-T+1;alive=v.F;g64=v.G;w64=v.W;return;}
  g+=v.G;f+=v.F;w+=v.W;reads+=v.reads;birth+=b;
  dg+=v.G!=ref.G;df+=v.F!=ref.F;dw+=v.W!=ref.W;
  peak=max(peak,(long long)v.G);
  if(!half&&2*v.G>=n*(n-1))half=j+1;
  if(!ninety&&10*v.G>=9*n*(n-1))ninety=j+1;
  if(r.o!=R{}){
   obs++;truth+=sizeR(r.o);fg+=prev.G;ff+=prev.F;
   for(int a=0;a<n;a++){yg+=pc(prev.g[a]&r.o[a]);yf+=pc(prev.f[a]&r.o[a]);}
  }
 }
};
void local(ofstream& f,int j,State base,const vector<Row>& seq){
 int u=j+1;while(u<T&&seq[u].o==R{})u++;
 for(auto& [mult,m]:seq[j].opt){
  State a=base,b=base;
  int w0=0,p0=0,wp=-1,gp=-1,h=-1,wa=-1,ga=-1,wn=-1,gn=-1,anyg=0,anyw=0,last=0,firstG=0;
  for(int l=j;l<=max(j+64,u+1);l++){
   View x=tick(a,seq[l],{}),y=tick(b,seq[l],l==j?m:Mask{});
   assert(sub(y.g,x.g)&&sub(y.f,x.f)&&sub(y.next,x.next)&&y.W<=x.W);
   int dw=x.W-y.W,dg=x.G-y.G;
   if(l==j){w0=dw;p0=sizeR(x.next)-sizeR(y.next);}
   if(l==u-1&&u<T){wp=dw;gp=dg;}
   if(l==u&&u<T){h=x.H-y.H;wa=dw;ga=dg;}
   if(l==u+1&&u<T){wn=dw;gn=dg;}
   if(l<=j+64){anyg+=bool(dg);anyw+=bool(dw);if(dg||dw)last=l-j;if(dg&&!firstG)firstG=l-j;}
  }
  f<<world<<','<<id<<','<<k<<','<<seq[j].t<<','<<sizeR(seq[j].o)<<','<<seq[j].ms[1].size()<<','<<mult<<','<<m.size()<<','<<w0<<','<<p0<<','<<(u<T?u-j:-1)<<','<<wp<<','<<gp<<','<<h<<','<<wa<<','<<ga<<','<<wn<<','<<gn<<','<<anyg<<','<<anyw<<','<<firstG<<','<<last<<'\n';
 }
}
Mask mask(){int z;cin>>z;Mask m(z);for(auto& x:m)cin>>x[0]>>x[1]>>x[2];return m;}
int main(){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 ofstream f("runs.csv"),l("forks.csv");
 f<<"world,id,k,N,T,arm,g,f,w,reads,birth,candG,candF,hitG,hitF,truth,obs,dW,dG,dF,peak,half,ninety,F64,G64,birth64,W64,lastBirth\n";
 l<<"world,id,k,t,edges,paths,mult,hidden,dW0,dP0,gap,dWpre,dGpre,dH,dWpost,dGpost,dWnext,dGnext,gTicks,wTicks,firstG,last\n";
 while(cin>>world>>id>>k>>n>>T){
  assert(n<=96);vector<Row>s(T+66);
  for(int i=0;i<T;i++){
   int cnt,opts;cin>>s[i].t>>cnt;
   while(cnt--){int a,b;cin>>a>>b;s[i].o[a]|=bit(b);}
   cin>>opts;
   if(opts){for(auto& x:s[i].ms)x=mask();while(opts--){int v;cin>>v;s[i].opt.emplace_back(v,mask());}}
  }
  State q[8];View prev[8];Stats stats[8];
  for(int j=0;j<T+64;j++){
   if(!s[j].opt.empty())local(l,j,q[0],s);
   View v[8];
   for(int a=0;a<8;a++){
    v[a]=tick(q[a],s[j],s[j].ms[a]);
    stats[a].add(j,s[j],v[a],prev[a],v[0]);
    if(a){assert(sub(v[a].f,v[0].f)&&sub(v[a].g,v[0].g)&&v[a].W<=v[0].W);
      assert(sub(v[1].f,v[a].f)&&sub(v[1].g,v[a].g)&&v[1].W<=v[a].W);}
    prev[a]=v[a];
   }
  }
  for(int a=0;a<8;a++){auto z=stats[a];f<<world<<','<<id<<','<<k<<','<<n<<','<<T<<','<<a<<','<<z.g<<','<<z.f<<','<<z.w<<','<<z.reads<<','<<z.birth<<','<<z.fg<<','<<z.ff<<','<<z.yg<<','<<z.yf<<','<<z.truth<<','<<z.obs<<','<<z.dw<<','<<z.dg<<','<<z.df<<','<<z.peak<<','<<z.half<<','<<z.ninety<<','<<z.alive<<','<<z.g64<<','<<z.b64<<','<<z.w64<<','<<z.lastBirth<<'\n';}
  f.flush();l.flush();
 }
}
