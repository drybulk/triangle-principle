#include "../../057/policy.hpp"
#include <cstring>
#include <fstream>
#include <sstream>
#include <vector>
using namespace std;
constexpr int N=39;
using Edge=pair<int,int>;

int pop(B x){return __builtin_popcountll(x);}
R pulse(B x){R i{};i[0]=x;EACH(j,x)i[j]=1;return i;}
B bits(int n,int prior){
 B y=0;
 for(int i=0;i<4;i++)if((n^prior)&bit(i))y|=bit(31+2*i+((prior>>i)&1));
 return y;
}
B via(const Graph &g,int a,int c){
 B t=0;
 EACH(b,g.g[a])if((g.g[b]&bit(c))&&bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(c)))t|=bit(b);
 return t;
}
string state(const Graph &g,Edge e){
 auto [a,b]=e;B x=bit(b);
 if(!(g.g[a]&x))return "-";
 string z=(g.derived[a]&x)?(g.longer[a]&x?"C":"D"):(g.longer[a]&x?"L":"O");
 return z+to_string(!!(g.f[a]&x));
}
vector<string> cols(string ln){stringstream s(ln);vector<string> v;string a;while(getline(s,a,','))v.push_back(a);return v;}
int main(){
 const string arm="cueConfirm";
 const int t0=21593,h0=1649;
 ifstream scene("../../057/post/post.csv"),raw("../../054/tier/raw/cueConfirm-3.csv");
 string line;getline(scene,line);
 int vis=-1,prior=-1;
 while(getline(scene,line)){
    auto v=cols(line);
    if(v[0]==arm&&v[1]=="3"&&v[2]=="2"&&v[4]==to_string(t0)){
       vis=stoi(v[7]);prior=stoi(v[6]);assert(stoi(v[24])==h0);
    }
 }
 assert(vis>=0&&prior>=0);
 getline(raw,line);
 Graph p,q;
 Law law{N,8,4,true,World};
 long dW=0,dP=0,dG=0,dF=0,first=-1,expires=-1,firstUse=-1,dEdge=0;
 int alt=N,alt0=N;
 ofstream log("trace.csv");
 log<<"tick,phase,delay,pre1,pre4,via1,via4,post1,post4,ttl1,ttl4,dW,dP,dGother,dFother\n";
 for(int t=0;t<36000;t++){
   assert(getline(raw,line));auto v=cols(line);
   B m=stoull(v[14]);if(t>=t0)m&=~B(96);
   if(t==t0)m=(m&(bit(31)-1))|bits(vis,prior);
   for(int h=0;h<2;h++){
     R i=pulse(h?bit(stoi(v[16])):m);
     int k=2*(t-t0)+h-h0;
     if(k<=0){
       step57(p,N,i,arm,2);
       if(!k){
         assert(p.life[32][5]==1&&state(p,{32,5})=="D1");
         q=p;q.life[32][5]=4;
       }
       continue;
     }
     auto a=p,b=q;
     R u=a.infer(law),v2=b.infer(law);
     long w=0,y=0,g=0,f=0;
     for(int l=0;l<N;l++){
       y+=pop(u[l]^v2[l]);
       EACH(j,a.g[l]|b.g[l]){
         auto reach=[&](const Graph&r)->B{
            if(!(r.g[l]&bit(j)))return 0;
            return ((r.f[l]&bit(j))?r.g[j]^r.f[j]:r.f[j])&~bit(l);
         };
         B diff=reach(a)^reach(b);w+=pop(diff);
         EACH(c,diff){
            const auto& r=(reach(a)&bit(c))?b:a;
            int n=pop(via(r,l,c));
            alt=min(alt,n);
            if(k==10)alt0=min(alt0,n);
         }
         if(diff&&!(l==32&&j==5))assert(j==32&&diff==bit(5));
       }
     }
     step57(p,N,i,arm,2);step57(q,N,i,arm,2);
     for(int l=0;l<N;l++){
       B other=~(l==32?bit(5):0);
       g+=pop((p.g[l]^q.g[l])&other);
       f+=pop((p.f[l]^q.f[l])&other);
     }
     auto normalized=q;
     normalized.life[32][5]=p.life[32][5];
     for(auto row:{&Graph::g,&Graph::f,&Graph::derived,&Graph::longer})
       (normalized.*row)[32]=((normalized.*row)[32]&~bit(5))|((p.*row)[32]&bit(5));
     assert(memcmp(&normalized,&p,sizeof p)==0);
     bool ff=(p.f[32]^q.f[32])&bit(5);
     if(ff&&first<0)first=k;
     if(w&&firstUse<0)firstUse=k;
     dEdge+=ff;dW+=w;dP+=y;dG+=g;dF+=f;
     bool death=(a.g[32]&~p.g[32])&bit(5);
     if(death&&expires<0)expires=k;
     if(death||k==expires+1||k==first||k==firstUse||y||g||f)
      log<<t<<','<<h<<','<<k<<','<<state(a,{32,5})<<','<<state(b,{32,5})<<','<<pop(via(a,32,5))<<','<<pop(via(b,32,5))<<','<<state(p,{32,5})<<','<<state(q,{32,5})<<','<<int(p.life[32][5])<<','<<int(q.life[32][5])<<','<<w<<','<<y<<','<<g<<','<<f<<'\n';
   }
 }
 assert(expires==9&&first==11783&&dEdge==36&&firstUse==10&&dW==3296&&!dP&&!dG&&!dF&&alt>0);
 ofstream out("summary.csv");
 out<<"beats,expiry,firstF,dFedge,firstUse,dW,dP,dGother,dFother,minOtherVia10,minOtherViaAll\n";
 out<<2*(36000-t0)-h0-1<<','<<expires<<','<<first<<','<<dEdge<<','<<firstUse<<','<<dW<<','<<dP<<','<<dG<<','<<dF<<','<<alt0<<','<<alt<<'\n';
}
