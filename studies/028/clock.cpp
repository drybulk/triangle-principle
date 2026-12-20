// g++ -std=c++17 -O3 clock.cpp -o /tmp/clock28
#include <bits/stdc++.h>
using namespace std;
using Batch=vector<int>;
using Input=map<double,Batch>;
constexpr int M=40, N=M*M;
struct Engine {
 int n,k,rule,protect,seed,ng=0,nf=0;
 int shortcut=-1;
 string clock="sync";
 mt19937 rng;
 double alarm[N]={},death[N]={},t=0;
 bool immortal=false;
 using Event=pair<double,int>;
 priority_queue<Event,vector<Event>,greater<Event>> q;
 long long births=0,blocked=0,tri=0,reads=0;
 int peak=0; double last=0,dead=0;
 ostream* audio=nullptr;
 double delay(int e){
   if(e==shortcut)return .75;
   if(clock=="sync")return 1;
   if(clock=="local"){unsigned x=e+seed*100003u;x=(x^(x>>16))*0x7feb352du;x=(x^(x>>15))*0x846ca68bu;return (x>>31)?1.25:.75;}
   double u=(rng()+.5)/4294967296.;
   return clock=="exp"?-log(u):.99+.02*u;
 }
 void reset(string name,int s){
   clock=name;seed=s;rng.seed(s);
   q={};births=blocked=tri=reads=0;peak=ng;last=t;dead=nf?0:t;
   double common=name=="shared"?delay(0):1;
   for(int i=0;i<n*n;i++){
     if(alarm[i])q.emplace(alarm[i]=t+(name=="shared"?common:delay(i)),i);
     if(death[i])q.emplace(death[i],i+N);
   }
 }
 double next(){
   while(!q.empty()){
     auto [v,e]=q.top();
     if(v==(e>=N?death[e-N]:alarm[e]))return v;
     q.pop();
   }
   return INFINITY;
 }
 Batch step(double now,const Batch &input={},bool record=false){
   t=now;
   Batch due,expire,w,fire;
   while(next()==t){
     int e=q.top().second;q.pop();
     if(e<N)due.push_back(e);else expire.push_back(e-N);
   }
   bitset<N> used,out;
   auto witness=[&](int a,int b,int c){
     if(a==c)return;
     tri++;
     if(record)w.push_back((a*n+b)*n+c);
     used[a*n+b]=used[b*n+c]=true;
     if(!out[a*n+c]){out[a*n+c]=true;fire.push_back(a*n+c);}
   };
   for(int e:due){
     int a=e/n,b=e%n;
     for(int i=0;i<n;i++){
       if(death[b*n+i]&&(rule==5||!alarm[b*n+i]))witness(a,b,i);
       if(rule==3&&death[i*n+a]&&!alarm[i*n+a])witness(i,a,b);
     }
   }
   if(!due.empty()){last=t;reads++;}
   for(int e:due){alarm[e]=0;nf--;}
   bitset<N> ext;
   for(int e:input){ext[e]=true;if(!out[e])fire.push_back(e);}
   sort(fire.begin(),fire.end());
   double common=clock=="shared"?delay(0):1;
   for(int e:fire){
     if(used[e]&&!ext[e]){blocked++;if(protect)continue;}
     if(!death[e]){
       ng++;
       if(!ext[e]){
         births++;
         if(audio)*audio<<setprecision(16)<<t<<" "<<e/n<<" "<<e%n<<"\n";
       }
     }
     death[e]=immortal?INFINITY:t+k;
     if(!immortal)q.emplace(death[e],e+N);
     if(!alarm[e]){
       nf++;q.emplace(alarm[e]=t+(clock=="shared"?common:delay(e)),e);
     }
   }
   for(int e:expire)if(death[e]==t){death[e]=0;ng--;if(alarm[e]){alarm[e]=0;nf--;}}
   if(!nf&&!dead)dead=t;
   peak=max(peak,ng);
   if(record)sort(w.begin(),w.end());
   return w;
 }
 void score(const Input &in){
   for(auto &[time,edges]:in){
     while(next()<time)step(next());
     step(time,edges);
   }
 }
 string state(double time){
   string key;
   for(int i=0;i<n*n;i++)if(death[i]){
     key+=char(i/256);key+=char(i%256);
     key+=char(immortal?1:1+lround(4*(death[i]-time)));
     key+=char(alarm[i]?1+lround(4*(alarm[i]-time)):0);
   }
   return key;
 }
 // Sample at alarm batches, never at empty grid slots.
 array<double,3> cycle(double stop){
   map<string,pair<int,double>> seen;
   int j=0;
   while(nf&&next()<=stop){
     double time=next();
     if(q.top().second<N){
       auto [it,fresh]=seen.emplace(state(time),make_pair(j,time));
       if(!fresh){
         int m=j-it->second.first;
         double span=time-it->second.second;
         Engine copy=*this;
         vector<Batch> ws;
         while(int(ws.size())<m){
           double x=copy.next();
           if(copy.q.top().second<N)ws.push_back(copy.step(x,{},true));
           else copy.step(x);
         }
         for(int p=1;p<=m;p++)if(m%p==0&&equal(ws.begin()+p,ws.end(),ws.begin()))
           return {double(m),span,double(p)};
       }
       j++;
     }
     step(time);
   }
   return nf?array<double,3>{-1,-1,-1}:array<double,3>{0,0,0};
 }
};
int main(int argc,char**argv){
 int id,n,rule,k,protect,seed;
 string name;
 double horizon;
 while(cin>>id>>n>>rule>>k>>protect>>name>>seed>>horizon){
   assert(n<=M);
   Input in; int m;cin>>m;
   while(m--){
     double x;int l;cin>>x>>l;auto&v=in[x];
     while(l--){int a,b;cin>>a>>b;v.push_back(a*n+b);}
   }
   Engine a{};a.n=n;a.k=k;a.rule=rule;a.protect=protect;
   if(argc>1){
     a.audio=&cout;a.reset(name,seed);a.score(in);
     double end=a.t+horizon;while(a.next()<=end)a.step(a.next());
     continue;
   }
   a.score(in);
   double start=a.t,stop=start+horizon;
   a.reset(name,seed);
   Engine b=a;
   auto [m0,span,w]=(name=="local"||name=="sync")?b.cycle(stop):array<double,3>{-2,-2,-2};
   double freeze=-2;
   if(w>2){
     b.immortal=true;
     for(int i=0;i<n*n;i++)if(b.death[i])b.death[i]=INFINITY;
     freeze=b.cycle(b.t+512)[2];
   }
   while(a.next()<=stop)a.step(a.next());
   cout<<id<<","<<rule<<","<<k<<","<<protect<<","<<name<<","<<seed<<","<<horizon<<","<<a.ng<<","<<a.nf<<","<<a.peak<<","<<a.births<<","<<a.blocked<<","<<a.tri<<","<<a.reads<<","<<setprecision(12)<<(a.nf?-1:a.dead-start)<<","<<m0<<","<<span<<","<<w<<","<<freeze<<"\n";
 }
 return 0;
}
