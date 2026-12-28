// Replay the recorded closed loop and mask one arriving signal in a local branch.
// Report the state of action -> sign before the next triangle read.
#include "graph.cpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
using namespace std;
struct Frame{B mask;int tie,action,pos,neg;bool awake;string food;};
int main(int argc,char**argv){
 ofstream persistence(argc==1?"persistence.csv":"/tmp/per54.csv");
 persistence<<"arm,seed,sign,arrival,last,next,ageMax,voteTicks,voteAwake,changed,changedAwake,Dvotes,Cvotes,after32,after32Awake,newSignD,signCpeak,signLpeak,firstEmpty,storedTicks,blockedAll,selectedFromSign,changedToUse,changedFromUse\n";
 ofstream o(argc==1?"links.csv":"/tmp/link54.csv");
 o<<"arm,seed,t,sign,previous,food,lag,awake,exec1,tie1,positive,negative,eligible,storedD,activeD,storedC,activeC,cut1,cutPositive,cutNegative\n";
 for(string arm:{"pin","cueConfirm","missConfirm","absentConfirm"})for(int seed:{3,4,5}){
   ifstream in("raw/"+arm+"-"+to_string(seed)+".csv");
   vector<Frame> frames;string line;getline(in,line);
   while(getline(in,line)){
      string v[28];stringstream s(line);
      for(auto& r:v)getline(s,r,',');
      if(v[27].empty())break;
      frames.push_back({stoull(v[14]),stoi(v[15]),stoi(v[16]),stoi(v[17]),stoi(v[18]),v[1].empty(),v[11]});
   }
   if(argc==1)assert(frames.size()==36000);
   Graph actual;
   struct Record{
      int start=-1,last=-1,votes=0,awake=0,diff=0,diffAwake=0,d=0,c=0,late=0,lateAwake=0,fresh=0,C=0,L=0,empty=-1,stored=0,blocked=0,chosen=0,in=0,out=0;
   } rec[2];
   auto dump=[&](int j,int end){
      auto &r=rec[j];
      if(r.start>=0)persistence<<arm<<','<<seed<<','<<(j?-1:1)<<','<<r.start<<','<<r.last<<','<<end<<','<<(r.last<0?-1:r.last-r.start)<<','<<r.votes<<','<<r.awake<<','<<r.diff<<','<<r.diffAwake<<','<<r.d<<','<<r.c<<','<<r.late<<','<<r.lateAwake<<','<<r.fresh<<','<<r.C<<','<<r.L<<','<<r.empty<<','<<r.stored<<','<<r.blocked<<','<<r.chosen<<','<<r.in<<','<<r.out<<'\n';
   };
   for(int t=0;t<int(frames.size());t++){
     auto &f=frames[t];
     if(f.mask&96){
       Graph factual=actual,without=actual;
       int k=(f.mask&32)?5:6;
       for(int u=t;u<=t+32&&u<int(frames.size());u++){
         auto z=frames[u];int r[11]{},s[11]{};
         auto origin=without;
         decide(&factual,arm.c_str(),z.mask,z.tie,0,r);
         B masked=u==t?z.mask&~B(96):z.mask;
         decide(&without,arm.c_str(),masked,z.tie,0,s);
         // Freeze the actual action, too. Only the predicted decisions are compared.
         without=origin;
         for(B x:{masked,bit(z.action)}){
            R i{};i[0]=x;EACH(j,x)i[j]=1;
            step52(without,39,i,arm);
         }
         assert(r[0]==z.action&&r[1]==z.pos&&r[2]==z.neg);
         int d=0,c=0,df=0,cf=0;
         for(int j=1;j<=4;j++)if(factual.g[j]&bit(k)){
           assert(factual.derived[j]&bit(k));
           int m=1<<(j-1);
           bool isC=factual.longer[j]&bit(k);
           (isC?c:d)|=m;
           if(factual.f[j]&bit(k))(isC?cf:df)|=m;
         }
         int eligible=k==5?z.pos:z.neg;
         assert(eligible==((d|c)&~(cf|df)));
         o<<arm<<','<<seed<<','<<t<<','<<(k==5?1:-1)<<','<<frames.at(t-1).action<<','<<frames.at(t-1).food<<','<<u-t<<','<<z.awake<<','<<z.action<<','<<z.tie+1<<','<<z.pos<<','<<z.neg<<','<<eligible<<','<<d<<','<<df<<','<<c<<','<<cf<<','<<s[0]<<','<<s[1]<<','<<s[2]<<'\n';
       }
     }
     Graph old=actual;int r[11]{};decide(&actual,arm.c_str(),f.mask,f.tie,0,r);assert(r[0]==f.action);
     for(int j:{0,1}){
       auto &m=rec[j];int k=5+j;
       if(f.mask&bit(k)){dump(j,t);m=Record{};m.start=t;}
       if(m.start<0)continue;
       int edges=0,permanent=0,temp=0;
       for(int v=0;v<39;v++){
         B present=actual.g[v]&(v==k?~B(0):bit(k));
         edges+=__builtin_popcountll(present);
         permanent+=__builtin_popcountll(present&actual.longer[v]&~actual.derived[v]);
         temp+=__builtin_popcountll(present&actual.longer[v]&actual.derived[v]);
         m.fresh+=__builtin_popcountll(present&~old.g[v]&actual.derived[v]&~actual.longer[v]);
       }
       if(!edges&&m.empty<0)m.empty=t;
       m.C=max(m.C,temp);m.L=max(m.L,permanent);
       int vote=r[j+1];
       bool stored=false;
       for(int a=1;a<=4;a++)stored|=bool(actual.g[a]&bit(k));
       m.stored+=stored;m.blocked+=stored&&!vote;
       m.chosen+=!!(vote&(1<<(r[0]-1)));
       if(vote){
         m.in+=r[0]==4&&f.tie!=3;
         m.out+=r[0]!=4&&f.tie==3;
         assert(m.empty<0);
         m.last=t;m.votes++;m.awake+=f.awake;
         m.diff+=r[0]!=f.tie+1;m.diffAwake+=r[0]!=f.tie+1&&f.awake;
         EACH(v,vote){
           assert(actual.derived[v+1]&bit(k));
           if(actual.longer[v+1]&bit(k))m.c++;else m.d++;
         }
         if(t-m.start>32){m.late++;m.lateAwake+=f.awake;}
       }
     }
   }
   dump(0,frames.size());dump(1,frames.size());
 }
}
