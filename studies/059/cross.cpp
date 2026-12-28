#include "policy.hpp"
#include <bits/stdc++.h>
using namespace std;
R pulse(B x){R i{};i[0]=x;EACH(b,x)i[b]=1;return i;}
pair<int,int> vote(const Graph&g,int tie,bool hide=false){
 B v[5]{},top=0;for(int a=1;a<5;a++){
  v[a]=g.g[a]&~g.f[a]&96;if(hide&&a==4)v[a]&=~(g.longer[a]&32);
  top|=v[a]&g.longer[a];
 }
 int best=-5,winner=0,nt=0;
 for(int j=0;j<4;j++){
  int a=(tie+j)%4+1;B p=v[a]&(top?g.longer[a]:~B(0));
  int score=bool(p&32)-int(bool(p&64));
  if(score>best)winner=a,nt=1,best=score;
  else if(score==best)nt++;
 }
 return {winner,nt};
}
int main(int argc,char**argv){
 string id=argv[1];ifstream in("../054/tier/raw/"+id+".csv");ofstream out("tmp/"+id+".cross");
 string line;getline(in,line);bool prior=false;int act=0;
 struct Trial{Graph g,before;ostringstream rec; int win,tie,start=-1,kept=0,read=0,pivotal=0;};
 map<pair<int,string>,Trial> cases;
 for(int t=0;t<36000;t++){
  assert(getline(in,line));stringstream s(line);string v[17];for(string&u:v)getline(s,u,',');
  B m=stoull(v[14]);int real=stoi(v[16]),tie=stoi(v[15]);
  for(int mode:{0,5,6})for(string arm:{"cueConfirm","missConfirm","absentConfirm"}){
   auto &z=cases[{mode,arm}];auto &g=z.g;
   if(prior&&(m&32)){
    assert(act==4);
    z.rec<<id<<','<<mode<<','<<arm<<','<<t<<','<<z.win<<','<<z.tie;
    for(int a=0;a<=4;a++){
     auto h=z.before;step59(h,39,pulse(a?bit(a):0),arm,0,mode);
     if(a==4)assert(!memcmp(&h,&g,sizeof g));
     auto d=step59(h,39,pulse(m),arm,0,mode);
     B mask=0;for(int b=1;b<=4;b++)if(d.promote[b]&32)mask|=bit(b);
     z.rec<<','<<mask;
    }
    assert(z.start<0);z.start=t;
   }
   auto d=step59(g,39,pulse(m),arm,0,mode);
   if(d.promote[4]&32)assert(prior&&(m&32));
   auto w=vote(g,tie);z.win=w.first;z.tie=w.second;
   if(g.longer[4]&32){
    z.kept++;
    if(!(g.f[4]&32)){z.read++;z.pivotal+=vote(g,tie,true).first!=w.first;}
   }
   z.before=g;step59(g,39,pulse(bit(real)),arm,0,mode);
  }
  prior|=bool(m&32);act=real;
 }
 for(auto&[key,z]:cases)if(z.start>=0)out<<z.rec.str()<<','<<z.kept<<','<<z.read<<','<<z.pivotal<<'\n';
}
