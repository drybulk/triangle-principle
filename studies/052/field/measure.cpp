#include <bits/stdc++.h>
#include "../../051/policy.hpp"
#include "../policy.hpp"
using namespace std;
constexpr int N=29;
constexpr Law law{N,8,4,true,World};
int cnt(B x){return __builtin_popcountll(x);}
R make(B on,B off=0){
 R i{};i[0]=on;EACH(j,off)i[j]=1;return i;
}
bool four(const string&a){return a.find('C')!=string::npos||a.find("Entry")!=string::npos;}
void step(State&s,const R&i,const string&a){
 if(four(a))step52(s.g,N,i,a);
 else step51(s,N,i,a);
}
struct View{
 State h;B p,w;
 View(State v,int u,const string&a):h(v){
  step(h,make(u?bit(u):0),a);
  p=h.g.infer(law)[0]&~B(7);
  w=u?h.g.g[u]&~h.g.f[u]&~B(7):0;
  assert(!(w&~p));
 }
};
struct Follow{
 B after,late,read,out;
 Follow(State h,B i,int u,B x,const string&a,bool dropOn=false,bool dropOff=false){
  step(h,make(dropOn?i&~x:i),a);
  auto&g=h.g;after=!!(g.longer[u]&x);
  for(int j=1;j<=128;j++)step(h,make(0,j==1?(dropOff?i&~x:i):0),a);
  late=!!(g.longer[u]&x);View v(h,u,a);read=!!(v.w&x);out=!!(v.p&x);
 }
};
void cut(ofstream&o,vector<R> t,int seed,int k,int u,int j,bool mask,B idle){
 const string a="absentI";B x=bit(j);int h=t.size();
 t.push_back({});B inj=mask?idle&~x:idle;
 t.push_back(make(inj));t.push_back(make(0,inj));t.resize(h+130);t.push_back(make(bit(u)));
 vector<State> path(1);
 for(auto&i:t){
   State v=path.back();step(v,i,a);path.push_back(v);
 }
 auto w=[&](const State&v){return bool(v.g.g[0]&bit(u)) && bool(v.g.g[u]&x) && bool(v.g.f[0]&bit(u))!=bool(v.g.f[u]&x);};
 if(!w(path.back()))return;
 assert(path.back().g.infer(law)[0]&x);
 for(int b=0;b<(int)t.size();b++)for(int e=0;e<N;e++)EACH(f,t[b][e]){
  auto q=t[b];q[e]&=~bit(f); State v=path[b];step(v,q,a);
  R y=path[b+1].g.infer(law),z=v.g.infer(law);
  int lost=0,gain=0;string lostEdges;for(int r=0;r<N;r++)EACH(l,y[r]&~z[r])lostEdges+=to_string(r)+">"+to_string(l)+" ";
  for(int r=0;r<N;r++){lost+=cnt(y[r]&~z[r]);gain+=cnt(z[r]&~y[r]);}
  for(int l=b+1;l<(int)t.size();l++)step(v,t[l],a);
  o<<seed<<','<<k<<','<<u<<','<<j<<','<<mask<<','<<b<<','<<e<<','<<f<<','<<(b<h?"history":b==h+1?"on":b==h+2?"off":"query")
   <<','<<lost<<','<<gain<<','<<!!(y[0]&~z[0]&x)<<','<<!!(y[u]&~z[u]&x)<<','<<!!(y[0]&~z[0]&bit(u))<<','<<!w(v)<<','<<!(v.g.infer(law)[0]&x)<<','<<lostEdges<<'\n';
 }
}
int main(){
 ofstream o("trace.csv"),c("counter.csv"),b("cuts.csv");
 o<<"arm,seed,k,Wv,Ws,Pv,Ponly,addedonly,contrastonly,up,drop,reup,confirm,actUp,actDrop,actReup\n";
 c<<"arm,seed,k,u,x,pre,preW,idle,mask,onOnly,offOnly,L128,W128,P128,maskW,onOnlyW,offOnlyW\n";
 b<<"seed,k,u,x,masked,tick,src,dst,kind,lost,gain,audioLost,linkLost,motorLost,lostW128,lostP128,lostEdges\n";
 ifstream f("../../050/field/live.csv");string line;getline(f,line);
 vector<string> arms={"pin","ttl128","cue","miss","absent","absentI"};
 for(string a:{"cue","miss","absent"})for(string v:{"C","Confirm","Entry"})arms.push_back(a+v);
 map<string,State> all;map<string,R> dropped;vector<R> tape;
 while(getline(f,line)){
    replace(line.begin(),line.end(),',',' ');istringstream s(line);
    int seed,k,gap,u,h;B p,q,idle,other;double d;array<B,8>e;
    s>>seed>>k>>gap>>u>>h>>p>>q;
    for(int j=0;j<8;j++)s>>d;
    s>>idle>>other;for(auto &v:e)s>>v;assert(s);
    if(!k){all.clear();dropped.clear();tape.clear();}
    B vel=e[0]&4095,common=e[0]&idle;
    vector<R> adds{make(bit(u))};B prev=bit(u);
    for(int j=0;j<gap-1;j++){adds.push_back(make(e[j],prev));prev=e[j];}
    assert(!prev&&vel&&!(common&4095));
    for(auto&a:arms){
        State&st=all[a];Graph&g=st.g;
        View on(st,u,a),off(st,0,a),opp(st,3-u,a);
        o<<a<<','<<seed<<','<<k<<','<<!!(on.w&vel)<<','<<!!(on.w&common)<<','<<!!(on.p&vel)<<','<<(on.p==vel)<<','<<((on.p&~off.p)==vel)<<','<<((on.p&~opp.p)==vel);
        EACH(j,common){
            B x=bit(j);
            Follow yes(off.h,idle,u,x,a),no(off.h,idle,u,x,a,true,true),noOn(off.h,idle,u,x,a,true,false),noOff(off.h,idle,u,x,a,false,true);
            c<<a<<','<<seed<<','<<k<<','<<u<<','<<j<<','<<!!(g.longer[u]&x)<<','<<!!(on.w&x)<<','<<yes.after<<','<<no.after<<','<<noOn.after<<','<<noOff.after<<','<<yes.late<<','<<yes.read<<','<<yes.out<<','<<no.read<<','<<noOn.read<<','<<noOff.read<<'\n';
            if(a=="absentI"){cut(b,tape,seed,k,u,j,false,idle);cut(b,tape,seed,k,u,j,true,idle);}
        }
        int up=0,drop=0,reup=0,confirm=0,au=0,ad=0,ar=0;
        for(auto&i:adds){
            auto old=g;
            step(st,i,a);
            if(!four(a))continue;
            for(int j=0;j<N;j++){
              B before=old.longer[j]&old.derived[j],after=g.longer[j]&g.derived[j];
              B gained=after&~before,lost=before&~g.longer[j],again=gained&dropped[a][j];
              up+=cnt(gained);drop+=cnt(lost);reup+=cnt(again);confirm+=cnt(before&g.longer[j]&~after);
              if(j==1||j==2){au+=cnt(gained&~B(7));ad+=cnt(lost&~B(7));ar+=cnt(again&~B(7));}
              dropped[a][j]|=lost;
            }
        }
        o<<','<<up<<','<<drop<<','<<reup<<','<<confirm<<','<<au<<','<<ad<<','<<ar<<'\n';
    }
    tape.insert(tape.end(),adds.begin(),adds.end());
 }
}
