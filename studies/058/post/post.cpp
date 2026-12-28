#include "../policy.hpp"
#include <array>
#include <cassert>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>
using namespace std;
constexpr int N=39;
constexpr B signs=96;
struct Row{B x;int tie,a,G,F;};
struct Trial{int vis,all,target,prior;};
R pulse(B x){R i{};i[0]=x; EACH(k,x)i[k]=1;return i;}
B bits(int n,int prior){
 B y=0;
 for(int i=0;i<4;i++)if((n^prior)&bit(i))y|=bit(31+2*i+((prior>>i)&1));
 return y;
}
struct Read{
  int plus=0,minus=0,winner=0,ties=0;
  bool diff(const Read &s) const{return plus!=s.plus||minus!=s.minus;}
};
Read votes(const Graph& g,int tie,int skip=0){
  Read z; B top=0;B avail[5]{};
  for(int a=1;a<=4;a++){
    assert(!(g.g[a]&~g.derived[a]&signs)); // action -> sign cannot be directly observed
    avail[a]=g.g[a]&~g.f[a]&signs;
    if(skip==1)avail[a]&=~g.longer[a]; // omit C
    if(skip==2)avail[a]&=g.longer[a];  // omit D
    top|=avail[a]&g.longer[a];
  }
  int best=-2;
  for(int j=0;j<4;j++){
    int a=(tie+j)%4+1;
    B p=avail[a]&(top?g.longer[a]:~B(0));
    if(p&32)z.plus|=1<<(a-1);
    if(p&64)z.minus|=1<<(a-1);
    int score=int(bool(p&32))-int(bool(p&64));
    if(score>best)z.winner=a,z.ties=1,best=score;
    else if(score==best)z.ties++;
  }
  return z;
}
int plusMask(const R& r){int m=0;for(int j=1;j<=4;j++)if(r[j]&32)m|=1<<(j-1);return m;}
B path(const Graph &g,int a,int b){
 if(!(g.g[a]&bit(b)))return 0;
 return ((g.f[a]&bit(b))?g.g[b]^g.f[b]:g.f[b])&~bit(a);
}
void test(const vector<Row>&v,int t,int first,Trial e,const Graph&g,string arm,int seed,int clk){
  assert(t>first&&e.all==e.target&&!(v[t].x&signs));
  Graph p=g,q=g;
  B a=bits(e.vis,e.prior),b=bits(e.target,e.prior);
  cout<<arm<<','<<seed<<','<<clk<<','<<first<<','<<t<<','<<t-first<<','<<e.prior<<','<<e.vis<<','<<e.all<<','<<e.target<<','<<(a!=b);
  int conclusion=-1,routesPresent=-1,routesRemoved=-1,shared=-1,signID=-1,actionID=-1;
  int merge=-1,W=-1,Wa=-1,P=-1,V=-1,A=-1,first4=-1,offC=-1,offD=-1,lag4=-1;
  struct Slice{
    int n=0,changed=0,p4=0,q4=0,pOnly=0,qOnly=0,pVote=0,qVote=0,first=-1,pm=0,qm=0,pn=0,qn=0,pw=0,qw=0,pt=0,qt=0;
  } stat[4]{};
  auto when=[](int&r,int val){if(r<0)r=val;};
  for(int j=t;j<36000;j++){
    int lag=j-t;Row r=v[j];
    for(int phase:{0,1}){
      int h=2*lag+phase;
      B u=phase?bit(r.a):(r.x&~signs),w=u;
      if(!h){u=(u&(bit(31)-1))|a;w=(w&(bit(31)-1))|b;if(a!=b)assert(u&&w);}
      if(h&&(Wa<0||conclusion<0)&&(clk<5||u)){
        for(int x=0;x<N;x++){
          if(W>=0&&(x<1||x>4))continue;
          B mp[2]{},mq[2]{};
          EACH(y,p.g[x]|q.g[x]){
            B left=path(p,x,y),right=path(q,x,y);
            if(clk==9&&!((u|1)&bit(x))){left&=(u|1);right&=(u|1);}
            B d=left^right;
            if(x>=1&&x<=4)for(int k=0;k<2;k++){
              if(left&bit(k+5))mp[k]|=bit(y);
              if(right&bit(k+5))mq[k]|=bit(y);
            }
            if(d)when(W,h);
          }
          for(int k=0;k<2;k++){
            if(mp[k]!=mq[k]&&Wa<0){
              Wa=h;actionID=x;signID=5+k;
              routesPresent=__builtin_popcountll(mp[k]);
              routesRemoved=__builtin_popcountll(mq[k]);
              shared=__builtin_popcountll(mp[k]&mq[k]);
            }
            if(bool(mp[k])!=bool(mq[k]))when(conclusion,h);
          }
        }
      }
      step58(p,N,pulse(u),arm,clk);
      step58(q,N,pulse(w),arm,clk);
      for(int k=1;k<=4;k++)if((p.f[k]^q.f[k])&signs)when(P,h);
      if(!phase){
        Read m=votes(p,r.tie),n=votes(q,r.tie);
        if(!lag){
          assert(!m.diff(n)&&m.winner==n.winner);
          cout<<','<<r.tie+1<<','<<plusMask(p.g)<<','<<plusMask(p.f)<<','<<plusMask(p.longer)<<','<<m.plus<<','<<m.minus<<','<<m.ties<<','<<m.winner<<','<<n.winner<<','<<votes(p,r.tie,1).winner<<','<<votes(p,r.tie,2).winner;
        }
        auto &z=stat[lag==0?0:lag<=32?1:lag<=128?2:3];
        z.n++;
        if(m.winner!=n.winner){
            z.changed++;
            z.p4+=m.winner==4;z.q4+=n.winner==4;
            z.pOnly+=m.winner==4&&m.ties==1;z.qOnly+=n.winner==4&&n.ties==1;
            if(z.first<0){z.first=lag;z.pm=m.plus;z.qm=n.plus;z.pn=m.minus;z.qn=n.minus;z.pw=m.winner;z.qw=n.winner;z.pt=m.ties;z.qt=n.ties;}
        }
        z.pVote+=!!(m.plus&8)&&!(n.plus&8);
        z.qVote+=!!(n.plus&8)&&!(m.plus&8);
        if(m.diff(n))when(V,lag);
        if(m.winner!=n.winner){
           when(A,lag);
           if(m.winner==4)when(first4,lag);
           if(votes(p,r.tie,1).winner!=votes(q,r.tie,1).winner)when(offC,lag);
           if(votes(p,r.tie,2).winner!=votes(q,r.tie,2).winner)when(offD,lag);
        }
        if((m.plus&8)&&!(n.plus&8))when(lag4,lag);
      }
      if(!memcmp(&p,&q,sizeof p)){merge=h;break;}
    }
    if(merge>=0)break;
  }
  if(a==b)assert(merge==0);
  for(int k:{merge,W,Wa,P,V,A,first4,offC,offD,lag4,conclusion,actionID,signID,routesPresent,routesRemoved,shared})cout<<','<<k;
  if(a!=b)for(int l=0;l<4;l++){
    auto &z=stat[l];
    cerr<<arm<<','<<seed<<','<<clk<<','<<t<<','<<l;
    for(int x:{z.n,z.changed,z.p4,z.q4,z.pOnly,z.qOnly,z.pVote,z.qVote,z.first,z.pm,z.qm,z.pn,z.qn,z.pw,z.qw,z.pt,z.qt})cerr<<','<<x;
    cerr<<'\n';
  }
  cout<<'\n';
}
int count(const R&r){int s=0;for(auto b:r)s+=__builtin_popcountll(b);return s;}
int main(int argc,char**argv){
 assert(argc==3);string arm=argv[1];int seed=stoi(argv[2]);
 ifstream prev("../../056/prop/prior.csv"),vis("../../055/vision/audit.csv"),raw("../../054/tier/raw/"+arm+"-"+to_string(seed)+".csv");
 string line;map<int,int> prior;map<int,Trial> events;
 getline(prev,line);while(getline(prev,line)){
   stringstream r(line);string s[4];for(auto &x:s)assert(getline(r,x,','));
   if(s[0]==arm&&stoi(s[1])==seed)prior[stoi(s[2])]=stoi(s[3]);
 }
 getline(vis,line);while(getline(vis,line)){
   stringstream r(line);string s[24];for(auto &x:s)assert(getline(r,x,','));
   if(s[0]==arm&&stoi(s[1])==seed){
      int t=stoi(s[2]);events[t]={stoi(s[16]),stoi(s[17]),stoi(s[23]),prior.at(t)};
   }
 }
 assert(!events.empty());vector<Row> v;int first=-1;
 getline(raw,line);while(getline(raw,line)){
   stringstream r(line);string s[25];for(auto &x:s)assert(getline(r,x,','));
   B x=stoull(s[14]);if(first<0&&(x&32))first=v.size();
   v.push_back({x,stoi(s[15]),stoi(s[16]),stoi(s[23]),stoi(s[24])});
 }
 assert(v.size()==36000);
 if(first<0||events.rbegin()->first<=first)return 0;
 for(int clk=0;clk<=9;clk++){
   Graph g,ref;
   for(int t=0;t<=events.rbegin()->first;t++){
     if(t>first&&events.count(t))test(v,t,first,events.at(t),g,arm,seed,clk);
     for(B x:{v[t].x,bit(v[t].a)}){
       auto i=pulse(x);step58(g,N,i,arm,clk);
       if(!clk){step52(ref,N,i,arm);assert(!memcmp(&g,&ref,sizeof g));}
     }
     if(!clk)assert(count(g.g)==v[t].G&&count(g.f)==v[t].F);
   }
 }
}
