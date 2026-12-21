// Study 31. Study 28 supplies the same score terminal state and deterministic delays.
#define main main28
#include "../028/clock.cpp"
#undef main
using U=uint64_t;
inline U bit(int i){return U(1)<<i;}
#define EACH(i,m) for(U _##i=(m),i;_##i && ((i=__builtin_ctzll(_##i)),true);_##i&=_##i-1)
constexpr int B=48;
struct W {
 U forward[B*B]={},back[B*B]={};
 bool same(const W& x,int n,int k)const{
   U m=bit(k)-1;
   for(int i=0;i<k;i++)for(int j=0;j<k;j++){
      int e=i*n+j;
      // Combine forward and backward witnesses by ordered triple.
      EACH(c,(forward[e]^x.forward[e])&m)
         if(bool((forward[e]&bit(c))||(back[j*n+c]&bit(i)))!=bool((x.forward[e]&bit(c))||(x.back[j*n+c]&bit(i))))return false;
      EACH(c,(back[e]^x.back[e])&m)
         if(bool((back[e]&bit(c))||(forward[c*n+i]&bit(j)))!=bool((x.back[e]&bit(c))||(x.forward[c*n+i]&bit(j))))return false;
   }
   return true;
 }
};
struct Model{
 int n,k,mode,t=0,ng=0,nf=0,q=0,maxq=0,maxg=0,pg=0,pf=0,high=0;
 int exp[B*B]={},lag[B*B]={};unsigned slot[B*B]={};
 bool eternal=false;
 long long wb=0,wa=0,born=0,tail=0,newall=0,unused=0,dues=0;
 Model(Engine a,int mode):n(mode?2*a.n:a.n),k(a.n),mode(mode){
   assert(n<B);
   for(int i=0;i<n;i++)for(int j=0;j<n;j++){
     int e=i*n+j,idx=(i<k&&j<k)?i*k+j:k*k+e;
     lag[e]=lround(4*a.delay(idx));
     if(i<k&&j<k){
       if(a.death[idx]){exp[e]=lround(4*(a.death[idx]-a.t));ng++;}
       if(a.alarm[idx]){slot[e]=1u<<lag[e];nf++;}
     }
   }
   pg=maxg=ng;pf=q=maxq=nf;high=pg;
 }
 string key()const{
   string out;out.reserve(n*n*2);
   for(int e=0;e<n*n;e++){out+=char(eternal?bool(exp[e]):exp[e]?exp[e]-t:0);out+=char(slot[e]);}
   return out;
 }
 void step(int end=0,W* rec=nullptr){
   t++;
   U out[B]={},in[B]={},g[B]={},make[B]={},used[B]={},extra[B]={},mask=bit(k)-1;
   for(int i=0;i<n;i++)for(int j=0;j<n;j++){
     int e=i*n+j;
     if(exp[e]){
       g[i]|=bit(j);
       if(!slot[e]){out[i]|=bit(j);in[j]|=bit(i);}
     }
   }
   auto name=[&](int i){return k+i%k;};
   auto attach=[&](int x,int y,int z){
     int p=name(x),r=name(y);
     extra[x]|=bit(p);extra[y]|=bit(r);extra[p]|=bit(z);
     if(mode==2)extra[r]|=bit(p);
   };
   for(int i=0;i<n;i++)for(int j=0;j<n;j++){
     int e=i*n+j;if(!(slot[e]&2))continue;
     U f=out[j]&~bit(i),b=in[i]&~bit(j);
     if(rec){rec->forward[e]=f;rec->back[e]=b;}
     dues++;if(!(f|b))unused++;
     wa+=__builtin_popcountll(f)+__builtin_popcountll(b);
     if(i<k&&j<k)wb+=__builtin_popcountll(f&mask)+__builtin_popcountll(b&mask);
     if(f|b)used[i]|=bit(j);
     used[j]|=f;make[i]|=f;
     EACH(x,b){used[x]|=bit(i);make[x]|=bit(j);}
     // A novel conclusion is absent and therefore never in 'used'.
     if(mode){
       EACH(z,f&~g[i])attach(i,j,z);
       EACH(x,b)if(!(g[x]&bit(j)))attach(x,i,j);
     }
   }
   pg=pf=q=ng=nf=0;
   for(int i=0;i<n;i++){
     U fresh=make[i]&~g[i];
     newall+=__builtin_popcountll(fresh);
     if(i<k){int a=__builtin_popcountll(fresh&mask);born+=a;if(t>end-512)tail+=a;}
     U fire=((make[i]&~used[i])|extra[i])&~bit(i);
     for(int j=0;j<n;j++){
       int e=i*n+j;slot[e]=(slot[e]>>1)&~1u;
       if(fire&bit(j)){exp[e]=t+32;slot[e]|=1u<<lag[e];}
       else if(!eternal&&exp[e]==t){exp[e]=0;assert(!slot[e]);}
       if(exp[e]){ng++;pg+=i<k&&j<k;}
       if(slot[e]){nf++;pf+=i<k&&j<k;q+=__builtin_popcount(slot[e]);}
     }
   }
   maxq=max(maxq,q);maxg=max(maxg,ng);high=max(high,pg);
 }
};
pair<int,int> period(Model a,int len,int k){
 int shift=-1;
 auto same=[&](int delta){
   auto x=a,y=a;int diff=0;
   for(int j=0;j<delta%len;j++)y.step();
   for(int j=0;j<len;j++){
     W p,q;x.step(0,&p);y.step(0,&q);
     diff+=!p.same(q,x.n,k);
     if(diff&&delta!=15)break;
   }
   if(delta==15)shift=diff;
   return !diff;
 };
 same(15);
 int p=len;
 for(int i=2;i<=p;i++)while(p%i==0&&same(p/i))p/=i;
 return {p,shift};
}
struct Result{int start=-1,len=-1,base=-1,total=-1,shift=-1,frozen=-1;};
Result run(Model &a,int budget,bool freeze=false){
 unordered_map<string,int> seen;
 Result r;int end=a.t+budget;
 while(a.t<=end){
   if(r.len<0){
     auto [it,ok]=seen.emplace(a.key(),a.t);
     if(!ok){
       r.start=it->second;r.len=a.t-r.start;seen.clear();
       tie(r.base,r.shift)=period(a,r.len,a.k);
       if(freeze)return r;
       r.total=a.k==a.n?r.base:period(a,r.len,a.n).first;
       if(r.total>2){Model f=a;f.eternal=true;r.frozen=run(f,2048,true).base;}
     }
   }
   if(a.t==end)break;
   a.step(end);
 }
 return r;
}
int main(){
 int n,m;
 cin>>n>>m;Input in;
 while(m--){int t,l;cin>>t>>l;auto &v=in[t];while(l--){int i,j;cin>>i>>j;v.push_back(i*n+j);}}
 Engine a{};a.n=n;a.k=8;a.rule=3;a.protect=1;a.score(in);a.reset("local",1);
 cout<<"mode,base_g,base_f,peak_base_g,g,f,peak_g,peak_queue,base_births,base_last128,all_births,base_W,all_W,due,unused,entry,span,base_period,all_period,shift,freeze_base"<<endl;
 for(int m:{0,1,2}){
   Model x(a,m);auto r=run(x,28000);
   cout<<m<<","<<x.pg<<","<<x.pf<<","<<x.high<<","<<x.ng<<","<<x.nf<<","<<x.maxg<<","<<x.maxq<<","<<x.born<<","<<x.tail<<","<<x.newall<<","<<x.wb<<","<<x.wa<<","<<x.dues<<","<<x.unused<<","<<r.start<<","<<r.len<<","<<r.base<<","<<r.total<<","<<r.shift<<","<<r.frozen<<endl;
   if(!m)assert(x.born==239937&&x.wb==55416688&&r.base==2590);
 }
}
