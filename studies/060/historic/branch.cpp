#include "../policy.hpp"
#include <bits/stdc++.h>
using namespace std;
R pulse(B x){R i{};i[0]=x;EACH(b,x)i[b]=1;return i;}
struct Vote{
 int winner=0,ties=0;B pos=0,neg=0;bool useC=false;
 Vote(const Graph& g,int tie,int cut=0){
  B v[5]{}, top=0;
  for(int a=1;a<=4;a++){
   v[a]=g.g[a]&~g.f[a]&96;
   if(cut==1)v[a]&=~g.longer[a];
   if(cut==2)v[a]&=g.longer[a];
   if(cut==3&&a==4)v[a]&=~B(32);
   top|=v[a]&g.longer[a];
  }
  useC=bool(top);
  int best=-5;
  for(int j=0;j<4;j++){
   int a=(tie+j)%4+1;B p=v[a]&(top?g.longer[a]:~B(0));
   if(p&32)pos|=bit(a);
   if(p&64)neg|=bit(a);
   int score=bool(p&32)-int(bool(p&64));
   if(score>best)winner=a,ties=1,best=score;
   else if(score==best)ties++;
  }
 }
};
struct Scene{int at,act,removed,tie; B before,after;};
int main(){
 string line;ifstream src("world.csv");getline(src,line);
 map<string,vector<Scene>> scenes;
 while(getline(src,line)){
  stringstream s(line);string v[10];for(auto &x:v)assert(getline(s,x,','));
  scenes[v[0]].push_back({stoi(v[2]),stoi(v[3]),stoi(v[4]),stoi(v[6]),stoull(v[5]),stoull(v[9])});
 }
 cout<<"tape,mode,arm,t,act,removed,winner,ties,positive,negative,Cread,withoutC,withoutD,without45,preC45,fixedUp,realUp,postC45\n";
 for(auto&[id,rows]:scenes){
  assert(rows.size()==6);
  vector<pair<B,int>> tape;ifstream f("../../054/tier/raw/"+id+".csv");getline(f,line);
  for(int t=0;t<rows[0].at;t++){
   assert(getline(f,line));stringstream s(line);string v[17];for(auto&x:v)assert(getline(s,x,','));
   tape.emplace_back(stoull(v[14]),stoi(v[16]));
  }
  for(int mode:{5,6})for(string arm:{"cueConfirm","missConfirm","absentConfirm"}){
   Graph hist;
   for(auto [m,a]:tape){
    step60(hist,39,pulse(m),arm,mode);
    step60(hist,39,pulse(bit(a)),arm,mode);
   }
   for(auto r:rows){
    Graph g=hist;step60(g,39,pulse(r.before),arm,mode);
    Vote w(g,r.tie);
    cout<<id<<','<<mode<<','<<arm<<','<<r.at+1<<','<<r.act<<','<<r.removed<<','<<w.winner<<','<<w.ties<<','<<w.pos<<','<<w.neg<<','<<w.useC;
    for(int k:{1,2,3})cout<<','<<Vote(g,r.tie,k).winner;
    cout<<','<<bool(g.longer[4]&32);
    step60(g,39,pulse(r.act?bit(r.act):0),arm,mode);
    auto after=[&](Graph&h,B m){
     auto d=step60(h,39,pulse(m),arm,mode);
     B flags=0;for(int a=1;a<=4;a++)if(d.promote[a]&32)flags|=bit(a);
     return flags;
    };
    auto fix=g;
    B fixed=after(fix,rows[4].after),real=after(g,r.after);
    cout<<','<<fixed<<','<<real<<','<<bool(g.longer[4]&32)<<'\n';
   }
  }
 }
}
