// Post-score experiment. The input, flat state, and local lags come from study 28.
#define main clock28_main
#include "../028/clock.cpp"
#undef main
using Mask=uint64_t;
int sole(Mask s){return s && !(s&(s-1)) ? __builtin_ctzll(s) : -1;}
struct Trial{
 int n,rule,mode,now=0,ng=0,nf=0,nq=0,peakq=0,peakg=0,peakfull=0,peakone=0;
 int death[N]={},lag[N]={},via[N],last=-1,extinct=-1;
 unsigned slot[N]={};
 Mask faces[N]={}; // audit only, omitted from transition and recurrence key
 bitset<N> active,read;
 long long births=0,tail=0,filtered=0,w=0,reads=0,misses=0,confluent=0;
 bool eternal=false;
 Trial(Engine& a,int m):n(a.n),rule(a.rule),mode(m),ng(a.ng),nf(a.nf),nq(nf),peakq(nf),peakg(ng){
   fill(via,via+N,-1);
   for(int e=0;e<n*n;e++){
     lag[e]=lround(4*a.delay(e));
     if(a.death[e])death[e]=lround(4*(a.death[e]-a.t));
     if(a.alarm[e]){slot[e]=1u<<lag[e];active[e]=true;}
   }
   if(!nf)extinct=0;
 }
 string key()const{
   string k;k.reserve(5*ng);
   for(int i=0;i<n*n;i++)if(death[i]){
     k+=char(i/256);k+=char(i%256);k+=char(eternal?1:death[i]-now);
     k+=char(slot[i]);k+=char(1+via[i]);
   }
   return k;
 }
 void tick(int end,Batch* record=nullptr){
   ++now;bitset<N> used;
   Mask make[N]={};int one[N];fill(one,one+n*n,-2);
   for(int e=0;e<n*n;e++)if(slot[e]&2){
     int a=e/n,b=e%n;
     auto candidate=[&](int x,int y,int z){
       if(x==z)return;
       int l=x*n+y,r=y*n+z,h=x*n+z;
       bool ok=via[l]!=z&&via[r]!=x;
       assert(ok==((faces[l]!=(1ULL<<z))&&(faces[r]!=(1ULL<<x))));
       if(!ok){filtered++;return;}
       ++w;used[l]=used[r]=true;
       if(record)record->push_back(l*n+z);
       make[h]|=1ULL<<y;
       if(one[h]==-2)one[h]=y;
       else if(one[h]!=y)one[h]=-1;
     };
     for(int j=0;j<n;j++){
       if(death[b*n+j]&&(rule==5||!slot[b*n+j]))candidate(a,b,j);
       if(rule==3&&death[j*n+a]&&!slot[j*n+a])candidate(j,a,b);
     }
   }
   if(record)sort(record->begin(),record->end());
   read|=used;reads+=used.count();nf=nq=0;
   int full=0,single=0;
   for(int e=0;e<n*n;e++){
     if((slot[e]&2)&&!used[e])misses++;
     slot[e]=(slot[e]>>1)&~1u;
     if(one[e]!=-2 && !(rule==3&&used[e])){
       if(!death[e]){
         ng++;births++;last=now;tail+=now>end-512;
         confluent+=one[e]==-1;
       }
       if(mode==2||(mode==1&&!death[e])){
         faces[e]=make[e];via[e]=one[e];
         assert(via[e]==sole(faces[e]));
       }
       death[e]=now+32;slot[e]|=1u<<lag[e];
     }else if(!eternal&&death[e]==now){
       assert(!slot[e]);death[e]=0;ng--;via[e]=-1;faces[e]=0;
     }
     if(slot[e]){active[e]=true;nf++;nq+=__builtin_popcount(slot[e]);}
     full+=__builtin_popcountll(faces[e]);single+=via[e]>=0;
   }
   if(!nf&&extinct<0)extinct=now;
   peakq=max(peakq,nq);peakg=max(peakg,ng);
   peakfull=max(peakfull,full);peakone=max(peakone,single);
 }
};
struct Cycle{int start=-1,span=-1,period=-1,shift=-1,turnover=-1,freeze=-1;};
Cycle check(Trial a,int span){
 vector<Batch> history;auto b=a.births;string key=a.key();
 for(int t=0;t<span;t++){history.emplace_back();a.tick(0,&history.back());}
 assert(a.key()==key);
 int p=1,shift=0;
 while(span%p||!equal(history.begin()+p,history.end(),history.begin()))p++;
 for(int j=0;j<span;j++)shift+=history[j]!=history[(j+15)%span];
 return {a.now-2*span,span,p,shift,int(a.births-b),-1};
}
Cycle run(Trial& a,int steps,bool freeze=false){
 int end=a.now+steps;
 unordered_map<string,int> seen;Cycle c;
 while(a.nf&&a.now<=end){
   if(c.span<0){
     auto [it,inserted]=seen.emplace(a.key(),a.now);
     if(!inserted){
       c=check(a,a.now-it->second);seen.clear();
       if(freeze)return c;
       if(c.period>2){
         Trial f=a;f.eternal=true;
         c.freeze=run(f,2048,true).period;
       }
     }
   }
   if(a.now==end)break;
   a.tick(end);
 }
 if(!a.nf){c={0,0,0,0,0,-1};while(a.now<end&&a.ng)a.tick(end);}
 return c;
}
int main(){
 int id,n,rule,seed,end,m;
 while(cin>>id>>n>>rule>>seed>>end>>m){
   Input in;
   while(m--){
     double t;int l;cin>>t>>l;auto &v=in[t];
     while(l--){int a,b;cin>>a>>b;v.push_back(a*n+b);}
   }
   Engine a{};a.n=n;a.k=8;a.rule=rule;a.protect=rule==3;
   a.score(in);a.reset("local",seed);
   for(int mode=0;mode<3;mode++){
     Trial x(a,mode);auto c=run(x,end);
     cout<<id<<","<<seed<<","<<mode<<","<<end<<","<<x.ng<<","<<x.nf<<","<<x.peakg<<","<<x.births<<","<<x.confluent<<","<<x.tail<<","<<x.last<<","<<x.extinct<<","<<x.w<<","<<x.filtered<<","<<x.active.count()<<","<<x.read.count()<<","<<(x.active&~x.read).count()<<","<<x.misses<<","<<x.peakq<<","<<x.peakfull<<","<<x.peakone<<","<<c.start<<","<<c.span<<","<<c.period<<","<<c.shift<<","<<c.turnover<<","<<c.freeze<<endl;
   }
 }
}
