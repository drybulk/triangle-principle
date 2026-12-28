#include "../../057/policy.hpp"
#include <cassert>
#include <cstring>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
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
// Single event excision at a->b->c or all pivots producing a->c.
// In 052 the only W-sensitive credit reads multi[u] & i[u].
// Cutting a non-observed a->c cannot change it; demotion reads the pre-state.
Graph cut(Graph old,const R&i,int clk,string arm,int a,int c,B omit){
 assert(!(i[a]&bit(c)));
 B seen=touches57(i,N);
 for(int j=0;j<N;j++){
    B due=clk==1?seen:((seen&bit(j))?~B(0):0);
    EACH(k,old.g[j]&~(old.longer[j]|due))++old.life[j][k];
 }
 auto g=project52(old);
 auto d=changes(g,N,i,arm=="missConfirm",false);
 R keep{};
 for(int j=0;j<N;j++){
    B prev=old.derived[j]&old.longer[j];
    d.demote[j]&=prev;
    keep[j]=(prev&~i[j]&~d.demote[j])|d.promote[j];
    g.longer[j]|=d.promote[j];g.derived[j]&=~d.promote[j];
    EACH(k,d.promote[j])g.life[j][k]=32;
 }
 Law law{N,8,4,true,World};
 R p=g.infer(law);
 assert(p[a]&bit(c));
 p[a]&=~bit(c);
 EACH(b,g.g[a]&~omit)if((g.g[b]&bit(c))&&bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(c)))p[a]|=bit(c);
 g.write(law,p,i);
 for(int j=0;j<N;j++){
   EACH(k,g.longer[j])g.life[j][k]=32;
   g.longer[j]&=~d.demote[j];g.derived[j]|=keep[j]|d.demote[j];
   EACH(k,d.demote[j])g.life[j][k]=4;
 }
 return g;
}
struct Probe {
 int first=-1,stored=-1,fDiff=0,gDiff=0,readDiff=0,readFirst=-1;
 string now[2],after[2];
};
struct Trial {
 string arm; int clk,t,prior,vis,removed,h0,a,c,n,m;
};
struct Tick{B x;int act;};
void when(int&k,int h){if(k<0)k=h;}
void run(const Trial &r, const vector<Tick>&trace, Graph p,ostream&o,ostream&events){
 Graph q=p;
 map<Edge,Probe> data;
 int count=0,gap=0,countSame=0,changed=0,one=0,all=0,extra=-1,unequal=0;
 B pp=0,qq=0;
 Graph swap;int ttlDiff=0,starDiff=0,singleF=0,swapF=0;
 int differentBytes=-1,ttlP=-1,ttlR=-1,restore=-1,ttlU=-1,ttlV=-1;
 string fsP="NA",fsR="NA";
 int firstF=-1,firstTime=-1;
 int end=2*(36000-r.t);
 for(int h=0;h<end;h++){
    auto row=trace.at(r.t+h/2);
    B x=h%2?bit(row.act):row.x&~B(96),y=x;
    if(!h){x=(x&(bit(31)-1))|bits(r.vis,r.prior);y=(y&(bit(31)-1))|bits(r.removed,r.prior);}
    R i=pulse(x),j=pulse(y);
    Graph pre=p,other=q;
    step57(p,N,i,r.arm,r.clk);
    step57(q,N,j,r.arm,r.clk);
    for(int a=1;a<=4;a++)for(int c:{5,6}){
       B u=via(pre,a,c),v=via(other,a,c);
       assert(bool(u)==bool(v));
       assert(!((p.f[a]^q.f[a])&bit(c)));
       if(u==v)continue;
       assert(h>=r.h0);
       ++count;gap+=pop(u)!=pop(v);countSame+=pop(u)==pop(v);changed+=pop(u^v);
       if(h==r.h0&&a==r.a&&c==r.c){
          assert(pop(u)==r.n&&pop(v)==r.m&&pop(u^v)==1&&!(v&~u));
          extra=__builtin_ctzll(u^v);pp=u;qq=v;
          EACH(b,u){data[{a,b}];data[{int(b),c}];}
          auto mask=cut(pre,i,r.clk,r.arm,a,c,u^v);
          assert(!memcmp(&p,&mask,sizeof p));one=1;
          auto full=cut(pre,i,r.clk,r.arm,a,c,u);
          all=!!((full.f[a]^p.f[a])&bit(c));
          unequal=memcmp(&full,&p,sizeof p)!=0;
          ttlU=(r.clk==1?a:extra);ttlV=(r.clk==1?extra:c);
          for(int l=0;l<N;l++)for(int m=0;m<N;m++)if(p.life[l][m]!=q.life[l][m]){
             ttlDiff++;starDiff+=r.clk==1?m==extra:l==extra;
          }
          auto matched=p;
          ttlP=p.life[ttlU][ttlV];ttlR=q.life[ttlU][ttlV];
          matched.life[ttlU][ttlV]=ttlR;
          swap=matched;
          restore=memcmp(&matched,&q,sizeof q)==0;
          differentBytes=0;
          for(unsigned k=0;k<sizeof p;k++)differentBytes+=reinterpret_cast<const unsigned char*>(&p)[k]!=reinterpret_cast<const unsigned char*>(&q)[k];
       }
    }
    if(h>r.h0){
       step57(swap,N,i,r.arm,r.clk);
       singleF+=!!((swap.f[ttlU]^p.f[ttlU])&bit(ttlV));
       swapF+=!!((swap.f[ttlU]^q.f[ttlU])&bit(ttlV));
    }
    if(h>=r.h0){
       if(firstF<0&&((p.f[ttlU]^q.f[ttlU])&bit(ttlV))){
          firstF=h;firstTime=r.t+h/2;
          fsP=state(p,{ttlU,ttlV});fsR=state(q,{ttlU,ttlV});
       }
       R rp{},rq{};
       pre.infer({N,8,4,true,World},&rp);
       other.infer({N,8,4,true,World},&rq);
       for(auto &[e,z]:data){
          auto [a,c]=e;B b=bit(c);
          if(h==r.h0){
             z.now[0]=state(pre,e);z.now[1]=state(other,e);
             z.after[0]=state(p,e);z.after[1]=state(q,e);
          }
          if(h>r.h0&&((rp[a]^rq[a])&b)){when(z.readFirst,h);z.readDiff++;}
          if((p.f[a]^q.f[a])&b){when(z.first,h);z.fDiff++;}
          if((p.g[a]^q.g[a])&b){when(z.stored,h);z.gDiff++;}
       }
    }
 }
 assert(extra>=0);
 int fEdges=0,gEdges=0,rEdges=0;
 auto prefix=[&](ostream&z){z<<r.arm<<','<<r.t<<','<<r.clk<<','<<r.h0<<','<<r.t+r.h0/2<<','<<r.a<<','<<r.c<<','<<extra;};
 for(auto &[e,z]:data){
    auto [a,c]=e;
    prefix(events);events<<','<<a<<','<<c<<','<<((a==extra||c==extra)?1:0)<<','<<z.now[0]<<','<<z.now[1]<<','<<z.after[0]<<','<<z.after[1]<<','<<z.first<<','<<z.fDiff<<','<<z.stored<<','<<z.gDiff<<','<<z.readFirst<<','<<z.readDiff<<'\n';
    fEdges+=!!z.fDiff;gEdges+=!!z.gDiff;rEdges+=!!z.readDiff;
 }
 prefix(o);o<<','<<pop(pp)<<','<<pop(qq)<<','<<end-r.h0<<','<<data.size()<<','<<fEdges<<','<<gEdges<<','<<rEdges<<','<<count<<','<<gap<<','<<countSame<<','<<changed<<','<<one<<','<<unequal<<','<<all<<','<<ttlU<<','<<ttlV<<','<<ttlP<<','<<ttlR<<','<<differentBytes<<','<<restore<<','<<firstF<<','<<firstTime<<','<<fsP<<','<<fsR<<','<<ttlDiff<<','<<starDiff<<','<<singleF<<','<<swapF<<'\n';
}
vector<string> cols(string ln){stringstream s(ln);vector<string> v;string a;while(getline(s,a,','))v.push_back(a);return v;}
int main(int argc,char**argv){
 assert(argc==4);string arm=argv[1];int clk=stoi(argv[2]);
 ifstream src("../../057/post/post.csv"),raw("../../054/tier/raw/"+arm+"-3.csv");
 string l;getline(src,l);map<int,Trial> hits;
 while(getline(src,l)){
   auto v=cols(l);auto n=[&](int j){return stoi(v.at(j));};
   if(v[0]==arm&&n(1)==3&&n(2)==clk&&n(10))hits[n(4)]={arm,clk,n(4),n(6),n(7),n(9),n(24),n(33),n(34),n(35),n(36)};
 }
 assert(hits.size()==2);
 vector<Tick> data;getline(raw,l);
 while(getline(raw,l)){auto v=cols(l);data.push_back({stoull(v[14]),stoi(v[16])});}
 assert(data.size()==36000);
 string prefix=string(argv[3])+"/"+arm+argv[2];ofstream o(prefix+".summary"),events(prefix+".edge");
 Graph g;
 for(int t=0;t<=hits.rbegin()->first;t++){
    if(hits.count(t))run(hits.at(t),data,g,o,events);
    for(B x:{data[t].x,bit(data[t].act)})step57(g,N,pulse(x),arm,clk);
 }
}
