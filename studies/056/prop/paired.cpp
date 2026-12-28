// Paired, forced replay; no graph state is added to the engine.
#include "../policy.hpp"
#include <cstring>
#include <fstream>
#include <sstream>
#include <cassert>
#include <iostream>
#include <vector>
#include <map>
using namespace std;
constexpr int N=39;
constexpr B signs=96;
struct Tick{B x;int a,tie,g,f;};
struct Event{int n,r;};
struct Read{
 int plus=0,minus=0,chosen=-1,ties=0;
 void add(int a,B p){
   if(p&32)plus|=1<<(a-1);
   if(p&64)minus|=1<<(a-1);
 }
 void finish(int tie){
   int best=-2;
   for(int j=0;j<4;j++){
     int m=(tie+j)%4;
     int score=((plus>>m)&1)-((minus>>m)&1);
     if(score>best)chosen=m+1,best=score,ties=1;
     else if(score==best)ties++;
   }
 }
 bool diff(const Read&r)const{return plus!=r.plus||minus!=r.minus;}
};
int count(R r){int z=0;for(auto x:r)z+=__builtin_popcountll(x);return z;}
R pulse(B x){R i{};i[0]=x;EACH(k,x)i[k]=1;return i;}
B bits(int n,int prior){
 B y=0;
 for(int i=0;i<4;i++)if((n^prior)&bit(i))y|=bit(31+2*i+((prior>>i)&1));
 return y;
}
// W(a,b,*) made at the next write, same XOR as Graph::infer.
B paths(const Graph&h,int a,int b){
 if(!(h.g[a]&bit(b)))return 0;
 return ((h.f[a]&bit(b))?(h.g[b]^h.f[b]):h.f[b])&~bit(a);
}
Read query(const Graph&h,int tie,B current,bool withSensor=false){
 Read r;B priority=0;B raw[5]{};
 for(int a=1;a<=4;a++){
    if(withSensor){EACH(s,current)raw[a]|=paths(h,s,a)&signs;}
    else raw[a]=h.g[a]&~h.f[a]&signs;
    priority|=raw[a]&h.longer[a];
 }
 for(int a=1;a<=4;a++)r.add(a,raw[a]&(priority?h.longer[a]:~B(0)));
 r.finish(tie);
 return r;
}
struct Track{
 int W=-1,Wa=-1,P=-1,G=-1,F=-1,read=-1,act=-1,merge=-1,paired=-1,joint=-1,jointAct=-1;
 int tieA=-1,tieB=-1,winA=-1,winB=-1,sTieA=-1,sTieB=-1;
 void when(int&k,int t){if(k<0)k=t;}
 void observe(const Graph&u,const Graph&v,int h){
    if(W<0)for(int a=0;a<N&&W<0;a++){
        EACH(b,u.g[a]|v.g[a])if(paths(u,a,b)!=paths(v,a,b)){W=h;break;}
    }
    for(int a=1;a<=4;a++){
      B p=0,q=0;
      EACH(b,u.g[a]|v.g[a]){
        B m=paths(u,a,b)&signs,n=paths(v,a,b)&signs;
        if(m!=n)when(Wa,h);
        p|=m;q|=n;
      }
      if(p!=q)when(P,h);
    }
 }
 void state(const Graph&u,const Graph&v,int h){
   for(int a=1;a<=4;a++){
     if((u.g[a]^v.g[a])&signs)when(G,h);
     if((u.f[a]^v.f[a])&signs)when(F,h);
   }
 }
};
void branch(ostream&o,string arm,int seed,const vector<Tick>&v,int t,Event e,int prior,int multi,const Graph&g,bool mute){
 Graph u=g,w=g;
 Track z;
 B su=bits(e.n,prior),sw=bits(e.r,prior);
 for(int j=t;j<(int)v.size();j++){
   int lag=j-t;
   Tick r=v[j];
   if(mute&&lag)r.x&=~signs;
   for(int sub=0;sub<2;sub++){
     int h=lag*2+sub;
     if(h)z.observe(u,w,h);
     B x=sub?bit(r.a):r.x,y=x;
     if(!h){x=(x&(bit(31)-1))|su;y=(y&(bit(31)-1))|sw;}
     step56(u,N,pulse(x),arm,multi,true,true,multi==2);
     step56(w,N,pulse(y),arm,multi,true,true,multi==2);
     z.state(u,w,h);
     if(!sub){
       auto p=query(u,r.tie,0),q=query(w,r.tie,0);
       if(p.diff(q)&&z.read<0){
         z.read=lag;z.tieA=p.ties;z.tieB=q.ties;z.winA=p.chosen;z.winB=q.chosen;
       }
       if(p.chosen!=q.chosen)z.when(z.act,lag);
       if(!lag){
          assert(!p.diff(q));
          auto m=query(u,r.tie,su,true),n=query(w,r.tie,sw,true);
          z.joint=m.diff(n);z.jointAct=m.chosen!=n.chosen;
          z.sTieA=m.ties;z.sTieB=n.ties;
          int unequal=0;
          EACH(s,su|sw)for(int a=1;a<=4;a++)unequal+=!!(((su&bit(s)?paths(u,s,a):0)^(sw&bit(s)?paths(w,s,a):0))&signs);
          z.paired=unequal;
       }
     }
     if(!memcmp(&u,&w,sizeof u)){z.merge=h;break;}
   }
   if(z.merge>=0)break;
 }
 o<<arm<<','<<seed<<','<<t<<','<<multi<<','<<prior<<','<<(e.n!=e.r);
 for(int val:{z.merge,z.W,z.Wa,z.P,z.G,z.F,z.read,z.act,z.tieA,z.tieB,z.winA,z.winB,z.paired,z.joint,z.jointAct,z.sTieA,z.sTieB})o<<','<<val;
 o<<'\n';
}
#ifndef PROP_LIBRARY
int main(int argc,char**argv){
 assert(argc==3||argc==4);bool mute=argc==4;
 string arm=argv[1];int seed=stoi(argv[2]);
 string fn=arm+"-"+to_string(seed);
 ofstream o(string(mute?"/tmp/muted56-":"/tmp/prop56-")+fn+".csv");
 map<int,int> previous;
 if(mute){
    ifstream src("prior.csv");string ln;getline(src,ln);
    while(getline(src,ln)){
       stringstream q(ln);string v[4];for(auto&x:v)assert(getline(q,x,','));
       if(v[0]==arm&&stoi(v[1])==seed)previous[stoi(v[2])]=stoi(v[3]);
    }
 }
 ifstream pairs("../../055/vision/audit.csv");
 string line;getline(pairs,line);
 map<int,Event> hits;
 while(getline(pairs,line)){
    stringstream in(line);string col[24];for(auto&x:col)assert(getline(in,x,','));
    if(col[0]==arm&&stoi(col[1])==seed)hits[stoi(col[2])]={stoi(col[16]),stoi(col[23])};
 }
 assert(!hits.empty());
 ifstream data("../../054/tier/raw/"+fn+".csv");assert(getline(data,line));
 vector<Tick> v;
 while(getline(data,line)){
   stringstream in(line);string c[25];for(auto&x:c)assert(getline(in,x,','));
   v.push_back({stoull(c[14]),stoi(c[16]),stoi(c[15]),stoi(c[23]),stoi(c[24])});
 }
 assert(v.size()==36000);
 for(int multi:{0,1,2}){

    Graph g;
    for(int j=0;j<=hits.rbegin()->first;j++){
       auto r=v[j];
       if(hits.count(j)){
         for(int p=0;p<=12;p++)if(!mute||p==previous.at(j))branch(o,arm,seed,v,j,hits.at(j),p,multi,g,mute);
         o.flush();
       }
       step56(g,N,pulse(r.x),arm,multi,true,true,multi==2);
       step56(g,N,pulse(bit(r.a)),arm,multi,true,true,multi==2);
       if(!multi)assert(count(g.g)==r.g&&count(g.f)==r.f);
    }
 }
}
#endif
