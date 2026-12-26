#include <bits/stdc++.h>
using namespace std;
using B=uint64_t;
using R=array<B,40>;
int id,rate,n,T,k,xorMode;
vector<R> I;
vector<B> L;
string note[40];
#define EACH(j,v) for(B j##r=(v),j=0; j##r && ((j=__builtin_ctzll(j##r)),true);j##r&=j##r-1)
B bit(int j){return B(1)<<j;}
int cnt(B x){return __builtin_popcountll(x);}
struct S{
 R g{},f{},h[8]{};
 int ix=0;
 B via(int a,int b)const{
   if(!(g[a]&bit(b)))return 0;
   bool on=f[a]&bit(b);
   return (xorMode?(on?g[b]^f[b]:f[b]):(on?g[b]:0)) & ~bit(a);
 }
 R read(R* multi=nullptr)const{
   R p{};
   for(int a=0;a<n;a++)EACH(b,xorMode?g[a]:f[a]){
     B v=via(a,b);
     if(multi)(*multi)[a]|=p[a]&v;
     p[a]|=v;
   }
   return p;
 }
 void put(R p,const R&o){
   for(int a=0;a<n;a++){
     f[a]=p[a]|o[a];h[ix][a]=f[a];
     B z=f[a];for(int j=0;j<k;j++)z|=h[j][a];g[a]=z;
   }
   ix=(ix+1)%k;
 }
 void step(const R&o){put(read(),o);}
};
struct Eval{
 int N=0,H=0,top=-1,m=0,y=0;
 double one()const{return m?double(y)/m:0;}
 void add(int freq,bool hit){
   N++;H+=hit;
   if(freq>top)top=freq,m=y=0;
   if(freq==top)m++,y+=hit;
 }
};
ofstream tally("tally.csv"),events("events.csv");
void run(){
 vector<S> pre(T+2);
 vector<int> next(T+3,T+1);
 for(int t=T;t;t--)next[t]=(I[t]==R{}?next[t+1]:t);
 int freq[40][40]{},last[40][40]{};
 vector<int> past;
 long long all=0,fresh=0,uniq=0,first=0,read=0,second=0;
 for(int t=1;t<T;t++){
   const S& s=pre[t];
   R mul{},p=s.read(&mul);
   S& full=pre[t+1];full=s;full.put(p,I[t]);
   R p2=full.read();
   S after=full;after.put(p2,I[t+1]);
   int l=0,r=0; R rp{};
   S rev,join;
   if(past.size()>=2){
     l=past[past.size()-2];r=past.back();rev=join=pre[l];
     R both{};for(int a=0;a<n;a++)both[a]=I[l][a]|I[r][a];
     for(int u=l;u<t;u++){
       rev.step(u==l?I[r]:(u==r?I[l]:I[u]));
       join.step(u==l?R{}:(u==r?both:I[u]));
     }
   }
   if(l)rp=rev.read();
   int target=next[t+2];
   S ref=after;
   if(target<=T)for(int u=t+2;u<target;u++)ref.step(I[u]);
   auto score=[&](const S&z,bool online){
     Eval v;
     if(target<=T)EACH(a,L[target-1]){
       B cand=online?((bit(n)-1)^bit(a)):z.g[a];
       EACH(c,cand){
         int f=freq[a][c];
         for(int u=t;u<target;u++)f+=(I[u][a]>>c)&1;
         if(!online||f)v.add(f,I[target][a]&bit(c));
       }
     }
     return v;
   };
   Eval base=score(ref,true),normal=score(ref,false);
   for(int a=0;a<n;a++)EACH(b,xorMode?s.g[a]:s.f[a]){
     B v=s.via(a,b);all+=cnt(v);v&=~s.g[a];fresh+=cnt(v);
     v&=~mul[a];uniq+=cnt(v);
     EACH(c,v&~I[t][a]){
       first++;
       // Remove one triangle. Its conclusion is unique and not in the input.
       S cut=s;R pc=p;pc[a]^=bit(c);cut.put(pc,I[t]);
       assert((full.g[a]^cut.g[a])==bit(c));
       R off=cut.read();
       int uses=0,new2=0,must=0;
       string example="-";
       for(int j=0;j<n;j++){
         B used=full.via(a,c);
         if(used&bit(j)){
           uses++;
           if(!(full.g[a]&bit(j))){
             new2++;
             if(!((off[a]|I[t+1][a])&bit(j)))must++,example=note[a]+">"+note[c]+">"+note[j];
           }
         }
         if(full.via(j,a)&bit(c)){
           uses++;
           if(!(full.g[j]&bit(c))){
             new2++;
             if(!((off[j]|I[t+1][j])&bit(c)))must++,example=note[j]+">"+note[a]+">"+note[c];
           }
         }
       }
       read+=uses>0;second+=must>0;
       cut.put(off,I[t+1]);
       int prior=0,expired=0,asleep=0,other=0,restore=0;string witness="-";
       for(int d=0;d<n;d++)if(d!=(int)b&&last[a][d]&&last[d][c]){
         prior++;
         bool x=s.g[a]&bit(d),y=s.g[d]&bit(c);
         if(x!=y){
            S test=s;test.g[a]|=bit(d);test.g[d]|=bit(c);
            if(test.via(a,d)&bit(c)){
                restore++;
                witness=note[d];
            }
         }
         if(!(s.g[a]&bit(d))||!(s.g[d]&bit(c)))expired++;else asleep++;
       }
       if(l)for(int d=0;d<n;d++)if(d!=(int)b&&(rev.via(a,d)&bit(c)))other++;
       auto status=[&](const S&z){
         if(!l)return -1;
         if(!(z.via(a,b)&bit(c)))return 0;
         if(z.g[a]&bit(c))return 1;
         for(int d=0;d<n;d++)if(d!=(int)b&&(z.via(a,d)&bit(c)))return 2;
         return 3;
       };
       int lag=0;S w=after;
       if(!uses)for(int dt=2;dt<=k&&t+dt<=T;dt++){
         if(w.f[a]&bit(c))break;
         if(w.via(a,c))lag=dt;
         for(int j=0;j<n;j++)if(w.via(j,a)&bit(c))lag=dt;
         if(lag)break;
         w.step(I[t+dt]);
       }
       if(target<=T)for(int u=t+2;u<target;u++)cut.step(I[u]);
       Eval comp=score(cut,false);
       int diff=0,hitdiff=0;
       if(target<=T)EACH(j,L[target-1]){
         B z=ref.g[j]^cut.g[j];diff+=cnt(z);hitdiff+=cnt(z&I[target][j]);
       }
       int chain=0;
       if(hitdiff&&must){
          for(int j=0;j<n;j++)EACH(z,p2[j]&~(off[j]|I[t+1][j]|full.g[j])){
             S alt=full; R q=p2;q[j]^=bit(z);alt.put(q,I[t+1]);
             for(int u=t+2;u<target;u++)alt.step(I[u]);
             bool find=false;
             EACH(y,L[target-1])if(I[target][y]&ref.g[y]&~cut.g[y]&~alt.g[y])find=true;
             chain+=find;
          }
       }
       int budget=min(normal.N,comp.N);
       auto eq=[&](Eval z){return budget?double(z.H)*budget/z.N:0.;};
       events<<id<<','<<rate<<','<<xorMode<<','<<k<<','<<t<<','<<note[a]<<','<<note[b]<<','<<note[c]<<','<<l<<','<<r<<','<<last[a][b]<<','<<last[b][c]<<','<<prior<<','<<expired<<','<<asleep<<','<<status(rev)<<','<<status(join)<<','<<other<<','<<uses<<','<<new2<<','<<must<<','<<example<<','<<lag<<','<<(target<=T?target:0)<<','<<normal.N<<','<<comp.N<<','<<normal.H<<','<<comp.H<<','<<diff<<','<<hitdiff<<','<<eq(normal)<<','<<eq(comp)<<','<<(normal.N?normal.one():base.one())<<','<<(comp.N?comp.one():base.one())<<','<<base.one()<<','<<base.N<<','<<(l && rev.g==s.g)<<','<<(l && rev.f==s.f)<<','<<(l && !(rp[a]&bit(c)))<<','<<restore<<','<<witness<<','<<chain<<'\n';
     }
   }
   if(I[t]!=R{})past.push_back(t);
   for(int a=0;a<n;a++)EACH(c,I[t][a])freq[a][c]++,last[a][c]=t;
 }
 tally<<id<<','<<rate<<','<<xorMode<<','<<k<<','<<all<<','<<fresh<<','<<uniq<<','<<first<<','<<read<<','<<second<<'\n';
}
int main(){
 tally<<"song,rate,xor,k,W,fresh,unique1,first,read,second\n";
 events<<setprecision(12)<<"song,rate,xor,k,t,a,b,c,left,right,ab,bc,prior,expired,sleep,reverse,join,other,uses,new2,must,example,lag,target,N,M,H,J,diff,hitdiff,eq,cutEq,one,cutOne,base,baseN,equalG,equalF,noRevWrite,restore,witness,chain\n";
 while(cin>>id>>rate>>n>>T){
   assert(n<40);for(int i=0;i<n;i++)cin>>note[i];
   I.assign(T+2,{});L.assign(T+2,0);
   for(int t=1;t<=T;t++){
     int m;cin>>m;while(m--){int e;cin>>e;I[t][e/n]|=bit(e%n);}
     cin>>L[t];if(!L[t])L[t]=L[t-1];
   }
   for(int u:{4,8}){k=u;for(xorMode=0;xorMode<2;xorMode++)run();}
 }
}
