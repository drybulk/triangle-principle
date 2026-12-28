#include "../054/tier/graph.cpp"
#include <fstream>
#include <sstream>
#include <vector>
#include <map>
using namespace std;
struct Tot {
 long ticks=0,stored=0,blocked=0,pre=0,post=0,same=0,preOnly=0,postOnly=0,neither=0,free=0,caused=0;
 long c0=0,c1=0,l=0,cd=0,recent=0,old=0,signal=0,eligible=0,sole=0;
 void dump(ostream&f){for(auto v:{ticks,stored,blocked,pre,post,same,preOnly,postOnly,neither,free,caused,c0,c1,l,cd,recent,old,signal,eligible,sole})f<<','<<v;f<<'\n';}
};
struct Pol{long pos=0,paths=0,ticks=0,c=0,nonTie=0,changed=0,food=0,bend=0,late=0;
 void add(int p,int m,int cp,int cm,int tie,bool avail,bool old){
  pos+=!!p;paths+=__builtin_popcount(p)+__builtin_popcount(m);ticks+=!!(p|m);c+=__builtin_popcount(cp&p)+__builtin_popcount(cm&m);late+=old&&p;
  int k=-1,best=-2,low=2;
  for(int j=0;j<4;j++){int a=(j+tie)%4;int s=((p>>a)&1)-((m>>a)&1);low=min(s,low);if(s>best)best=s,k=a;}
  nonTie+=best!=low;changed+=k!=tie;food+=avail;bend+=avail&&k==3;
 }
};
R contact(B x){R i{};i[0]=x;EACH(a,x)i[a]=1;return i;}
int main(){
 ofstream trig("signals.csv");
 trig<<"arm,seed,t,sign,action,firstActive,stored,secondActive,xorPivots,eligible,sole,promotedIfIsolated,quietCafterIsolation\n";
 ofstream f("phases.csv"),r("read.csv");
 f<<"arm,seed,sign,from,ticks,storedTicks,blockedTicks,activeBefore,activeAfter,both,beforeOnly,afterOnly,neither,freeBeforeTicks,queryCaused,Cbefore,Cafter,Lbefore,demoted,freshAfter,alreadyStored,arrivals,eligible,sole\n";
 r<<"arm,seed,mode,paths,ticks,Creads,nonTie,changed,opportunities,bendAtOpportunity,positiveAfter32,positiveTicks\n";
 for(string arm:{"pin","cueConfirm","missConfirm","absentConfirm"})for(int seed:{3,4,5}){
   ifstream in("../054/tier/raw/"+arm+"-"+to_string(seed)+".csv");string line;getline(in,line);
   Graph g;Tot tot[2],focus;map<string,Pol> table;int last=-1;
   for(int t=0;t<36000;t++){
    assert(getline(in,line));stringstream ss(line);string v[28];for(auto&x:v)assert(getline(ss,x,','));
    B mask=stoull(v[14]);int tie=stoi(v[15]),a=stoi(v[16]);bool avail=v[1].empty()&&(v[3]=="eat"||v[3]=="pick");
    if(mask&32)last=t;
    auto i=contact(mask);
    auto credit=changes(project52(g),N,i,false,false);
    for(int k=0;k<2;k++)if(mask&bit(5+k)){
      auto&x=tot[k];x.signal++;
      for(int j=1;j<=4;j++){
       B b=bit(5+k),pivots=0;
       EACH(m,g.g[0])if((g.g[m]&b)&&(bool(g.f[0]&bit(m))!=bool(g.f[m]&b)))pivots|=bit(m);
       bool ok=(g.f[0]&bit(j))&&(g.g[j]&~g.f[j]&b);
       bool up=false,read=false;
       if(ok){
          Graph h=g;
          EACH(m,pivots&~bit(j)){h.f[0]&=~bit(m);h.g[0]&=~bit(m);h.derived[0]&=~bit(m);h.longer[0]&=~bit(m);h.life[0][m]=0;}
          auto d=step52(h,N,i,arm);up=d.promote[j]&b;
          read=h.longer[j]&h.derived[j]&~h.f[j]&b;
       }
       trig<<arm<<','<<seed<<','<<t<<','<<(k?-1:1)<<','<<j<<','<<!!(g.f[0]&bit(j))<<','<<!!(g.g[j]&b)<<','<<!!(g.f[j]&b)<<','<<pivots<<','<<ok<<','<<!!(credit.promote[j]&b)<<','<<up<<','<<read<<'\n';
       x.eligible+=!!((g.f[0]&bit(j))&&(g.g[j]&~g.f[j]&bit(5+k)));
       x.sole+=!!(credit.promote[j]&bit(5+k));
      }
    }
    step52(g,N,i,arm);auto before=g,blank=g;
    step52(blank,N,{},arm);
    step52(g,N,contact(bit(a)),arm);
    assert(count(g.g)==stoi(v[23])&&count(g.f)==stoi(v[24]));
    int P[2]{},M[2]{},C[2][2]{},S[2][2]{};
    for(int k=0;k<2;k++){
      B b=bit(5+k);int pre=0,post=0,sham=0;
      for(int j=1;j<=4;j++){
       int q=1<<(j-1);
       if(before.f[j]&b)pre|=q;
       if(g.f[j]&b)post|=q;
       if(blank.f[j]&b)sham|=q;
       for(int h=0;h<2;h++){auto&g0=h?g:before;
        if(g0.g[j]&b)S[h][k]|=q;
        if(g0.longer[j]&b)C[h][k]|=q;
        if(g0.g[j]&~g0.f[j]&b)(k?M:P)[h]|=q;
       }
      }
      assert(post==sham&&S[1][k]==(int(bool(blank.g[1]&b))|int(bool(blank.g[2]&b))<<1|int(bool(blank.g[3]&b))<<2|int(bool(blank.g[4]&b))<<3));
      assert((k?M:P)[1]==stoi(v[17+k]));
      auto tally=[&](Tot&x){
       x.ticks++;x.stored+=!!S[1][k];x.blocked+=S[1][k]&&!(k?M:P)[1];
       int z=post;
       x.pre+=__builtin_popcount(pre);x.post+=__builtin_popcount(z);
       x.same+=__builtin_popcount(z&pre);x.postOnly+=__builtin_popcount(z&~pre);
       x.preOnly+=__builtin_popcount(pre&~z);x.neither+=4-__builtin_popcount(pre|z);
       x.free+=!!(S[1][k]&&!(k?M:P)[1]&&(k?M:P)[0]);
       x.caused+=__builtin_popcount(z&~sham);
       x.c0+=__builtin_popcount(C[0][k]);x.c1+=__builtin_popcount(C[1][k]);x.cd+=__builtin_popcount(C[0][k]&~C[1][k]);
       x.recent+=__builtin_popcount(z&~S[0][k]);x.old+=__builtin_popcount(z&S[0][k]);
       for(int j=1;j<=4;j++)x.l+=!!(before.longer[j]&~before.derived[j]&b);
      };
      tally(tot[k]);if(!k&&arm=="cueConfirm"&&seed==3&&t>=21606)tally(focus);
    }
    for(int h:{0,1}){
      int p=P[h],m=M[h],cp=C[h][0],cm=C[h][1];string code=h?"post":"pre";
      auto add=[&](string kind,int y,int z){table[code+kind].add(y,z,cp,cm,tie,avail,last>=0&&t-last>32);};
      add("_all",p,m);add("_long",p&cp,m&cm);
      if((p&cp)|(m&cm))add("_priority",p&cp,m&cm);else add("_priority",p,m);
      add("_stored",S[h][0]&cp,S[h][1]&cm);
    }
   }
   for(int k:{0,1}){f<<arm<<','<<seed<<','<<(k?-1:1)<<",0";tot[k].dump(f);}
   if(focus.ticks){f<<arm<<",3,1,21606";focus.dump(f);}
   for(auto &[name,z]:table)r<<arm<<','<<seed<<','<<name<<','<<z.paths<<','<<z.ticks<<','<<z.c<<','<<z.nonTie<<','<<z.changed<<','<<z.food<<','<<z.bend<<','<<z.late<<','<<z.pos<<'\n';
 }
}
