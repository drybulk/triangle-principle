#define MIN_READ
#include "../../053/read.cpp"
}
using namespace std;
// Exact Gate #5 period under the ordinary no-input continuation.
wstring witnesses(const Graph&g){
 wstring w;
 for(int a=0;a<n;a++)EACH(b,g.g[a])EACH(c,g.g[b]&~bit(a))
   if(bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(c)))w+=wchar_t(49*a+7*b+c);
 return w;
}
bool single405(const Graph&g){
 auto w=witnesses(g);
 int touched=0;
 for(wchar_t id:w){
   int a=id/49,b=(id%49)/7,c=id%7;
   if((a==0&&b==5)||(b==0&&c==5))touched++;
 }
 return touched==1&&w.find(wchar_t(49*4+5))!=wstring::npos;
}
int main(){
 auto t=scene53.tape();
 ofstream out("repeat.csv");
 out<<"mask80,mask116,beforeEqual,afterEqual,only405at116,lostPat116,query128,preperiod,statePeriod,Wperiod,cleanPhases,strictPhases\n";
 for(int first:{0,1})for(int second:{0,1}){
   Graph g,before,after;B p=0;
   bool samePre=false,samePost=false,sole=false;
   int lost=0;
   for(int j=0;j<138;j++){
     auto i=edges(p,t[j],false);p=t[j];
     if(j==80){assert(i==R{}&&single405(g));before=g;}
     if(j==116){assert(i==R{});samePre=same(g,before);sole=single405(g);}
     if((j==80&&first)||(j==116&&second)){
        Stats s;tick(g,i,bit(5),"Ponly",s);if(j==116)lost=s.lostP;
     }else step52(g,n,i,arm);
     if(j==80)after=g;
     if(j==116)samePost=same(g,after);
   }
   if(first)assert(samePre&&sole);
   auto h=g;wait51(h,arm);Probe query(h,arm,scene53);
   map<string,int> seen;vector<wstring>w;vector<int>strict,clean;
   while(seen.emplace(key(g),w.size()).second){
     w.push_back(witnesses(g));Probe a(g,arm,scene53);clean.push_back(a.clean);strict.push_back(a.masks=="0:1:2/0:1:2");
     step52(g,n,{},arm);assert(w.size()<100000);
   }
   int start=seen.at(key(g)),period=int(w.size())-start;
   int d=1;
   for(;d<=period;d++)if(period%d==0&&equal(w.begin()+start,w.end()-d,w.begin()+start+d))break;
   out<<first<<','<<second<<','<<samePre<<','<<samePost<<','<<sole<<','<<lost<<','<<query.masks<<','<<start<<','<<period<<','<<d<<','<<accumulate(clean.begin()+start,clean.end(),0)<<','<<accumulate(strict.begin()+start,strict.end(),0)<<'\n';
 }
}
