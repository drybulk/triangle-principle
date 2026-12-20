#define ORBIT29
#include "events.cpp"
int main(){
 int id,n,rule,seed,target,only,m,pre,horizon;
 string name;
 while(cin>>id>>n>>rule>>seed>>target>>only>>name>>pre>>horizon>>m){
   Input in;
   while(m--){
     double t;int l;cin>>t>>l;auto&v=in[t];
     while(l--){int a,b;cin>>a>>b;v.push_back(a*n+b);}
   }
   Engine a{};a.n=n;a.k=8;a.rule=rule;a.protect=true;
   a.score(in);a.reset(name,seed);
   World b(a,All,target,only);
   for(int t=0;t<pre;t++)b.tick(0);
   string key=b.key();
   for(int i=0;i<n*n;i++)for(auto& v:b.count[i])if(v)v=1;
   for(int life:{28,36}){
     auto alt=b;alt.k=life;auto g=gate(alt,28000);
     cout<<seed<<",ttl,"<<life<<","<<g.wt<<"\n";
   }
   int len=2590;
   vector<string> seq(n*n*n+3*n*n,string(len,0));
   vector<long long> birth(len);
   for(int t=0;t<len;t++){
     Batch w;
     long long j=b.births;
     b.tick(0,&w);
     birth[t]=b.births-j;
     for(int x:w)if(x>=0)seq[x][t]=1;
     for(int i=0;i<n*n;i++){
       seq[n*n*n+i][t]=bool(b.death[i]);
       seq[n*n*n+n*n+i][t]=bool(b.slots[i]);
     }
     for(int x:w)if(x>=0){
       seq[n*n*n+2*n*n+x/n][t]=1;
       seq[n*n*n+2*n*n+x%(n*n)][t]=1;
     }
   }
   assert(b.key()==key);
   Count low=LIMIT;
   for(int i=0;i<n*n;i++)for(auto v:b.count[i])if(v)low=min(v,low);
   cout<<seed<<",summary,"<<low<<","<<accumulate(birth.begin(),birth.end(),0LL)<<"\n";
   for(int j=0;j<int(seq.size());j++){
     auto& v=seq[j];
     if(v.find(char(1))==string::npos)continue;
     int p=1;
     while(len%p||v.compare(p,len-p,v,0,len-p))p++;
     int k=j-n*n*n;
     string label=k<0?"W":k<n*n?"G":k<2*n*n?"F":"read";
     if(label=="G"&&(p==35||p==37))assert(p==32+b.lag[k]);
     cout<<seed<<","<<label<<","<<(k<0?j:k%(n*n))<<","<<p<<"\n";
   }
 }
}
