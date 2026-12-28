#include "policy.hpp"
#include <bits/stdc++.h>
using namespace std;
int pc(B x){return __builtin_popcountll(x);}
R pulse(B x){R i{};i[0]=x;EACH(b,x)i[b]=1;return i;}
B via(const Graph&g,int a,int c){
 B p=0;
 EACH(b,g.g[a])if((g.g[b]&bit(c))&&(bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(c))))p|=bit(b);
 return p;
}
int main(int argc,char**argv){
 string name=argv[1],policy=name.find("miss")!=string::npos?"missConfirm":"absentConfirm";
 int mode=name[1]-'0';
 Graph g,base;
 ifstream f("raw/"+name+".csv");string line;getline(f,line);
 long on=0,off=0,old=0,fresh=0,ex=0,credits=0,revert=0,ctrlDrop=0;
 ofstream signals("tmp/"+name+".sig");
 int t=0;
 while(getline(f,line)){
  string v[36];stringstream s(line);for(auto&x:v)assert(getline(s,x,','));
  assert(t==stoi(v[0]));
  B mask=stoull(v[14]);int act=stoi(v[16]),tie=stoi(v[15]);
  int up=0;
  if(mask&32){
    B p=via(g,0,5);
    signals<<name<<','<<t<<','<<!!(g.g[4]&32)<<','<<!!(g.f[4]&32)<<','<<pc(p)<<','<<!!(p&16)<<','<<p<<','<<v[27]<<'\n';
  }
  for(int h=0;h<2;h++){
   R i=pulse(h?bit(act):mask);
   auto before=g;
   auto d=step60(g,39,i,policy,mode);
   for(int a=1;a<=4;a++)if(d.promote[a]&32)up|=1<<(a-1);
   if(mode==0){
    step52(base,39,i,policy);assert(!memcmp(&base,&g,sizeof g));revert++;
   }
   if(mode==6||mode==7){
    Graph control=before;
    step52(control,39,i,policy);
    B dst=0;for(auto x:i)dst|=x;
    long delta=0;
    for(int a=0;a<39;a++){
     B blocked=control.f[a]&control.derived[a]&~control.longer[a]&((dst&bit(a))?~B(0):0);
     B existing=blocked&before.derived[a]&~before.longer[a],birth=blocked&~before.g[a];
     old+=pc(existing);fresh+=pc(birth);
     B drop=existing|(mode==7?birth:0); // A demoted C is neither.
     control.f[a]&=~drop;delta+=pc(drop);
    }
    assert(!memcmp(&control,&g,sizeof g));
    on+=delta!=0;off+=delta==0;
   }
   // A one-beat, common-history control for credit priority on mode 5.
   if(mode==5){
    Graph other=before;
    for(int a=0;a<39;a++)EACH(b,other.f[a]&~other.derived[a])other.life[a][b]&=127;
    auto d0=step60(other,39,i,policy,6);
    for(int a=0;a<39;a++){
     ex+=pc(d.promote[a]^d0.promote[a]);credits+=pc(d.promote[a]);ctrlDrop+=pc(d.demote[a]^d0.demote[a]);
    }
    on+=d.promote!=d0.promote;off+=d.promote==d0.promote;
   }
   if(h==0){
    B top=0;
    for(int a=1;a<=4;a++)top|=g.g[a]&~g.f[a]&g.longer[a]&96;
    int best=-2,choice=0,num=0,plus=0,minus=0;
    for(int j=0;j<4;j++){
     int a=(tie+j)%4+1;
     B votes=g.g[a]&~g.f[a]&(top?g.longer[a]:~B(0));
     if(votes&32)plus|=1<<(a-1);
     if(votes&64)minus|=1<<(a-1);
     int z=bool(votes&32)-int(bool(votes&64));
     if(z>best){choice=a;num=1;best=z;}else if(z==best)num++;
    }
    assert(choice==act&&num==stoi(v[19])&&plus==stoi(v[17])&&minus==stoi(v[18]));
   }
  }
  int G=0,F=0;for(int a=0;a<39;a++)G+=pc(g.g[a]),F+=pc(g.f[a]);
  assert(G==stoi(v[23])&&F==stoi(v[24])&&up==stoi(v[27]));t++;
 }
 assert(t==36000);
 cout<<name<<','<<2*t<<','<<revert<<','<<on<<','<<off<<','<<old<<','<<fresh<<','<<ex<<','<<credits<<','<<ctrlDrop<<'\n';
}
