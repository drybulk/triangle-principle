#include <bits/stdc++.h>
#include "../policy.hpp"
using namespace std;
static int pc(B x){return __builtin_popcountll(x);}
struct Row{
 long triangles=0,P=0,births=0,only6=0,onlyAlt=0,deltaF=0,leftNew=0,rightNew=0;
 long candidates=0,hits=0,full=0,drop=0,silent=0,fresh=0,G=0,F=0,up=0,down=0;
 double eq6=0,ref6=0;
 double one=0,same=0,base=0,sizePart=0,hitPart=0;
};
struct View {int n=0,h=0;double inv=0;};
View view(const Graph&g,B prev,const R&i){
 View x;
 EACH(a,prev){x.n+=pc(g.g[a]);x.h+=pc(g.g[a]&i[a]);}
 if(x.n)x.inv=1./x.n;
 return x;
}
int main(){
 int id,rate,n,T,songs=0;
 cout<<setprecision(14)<<"song,lap,arm,mode,candidates,hits,one,equal,ref,sizePart,hitPart,full,G,F,dropOld,silentOld,dropFresh,up,down,eq6,ref6,triangles,P,births,deltaF,only6,onlyAlt,leftNew,rightNew\n";
 while(cin>>id>>rate>>n>>T){
  string label;for(int j=0;j<n;j++)cin>>label;
  vector<R> tape(T);vector<B> src(T);
  for(int t=0;t<T;t++){
   int l;cin>>l;while(l--){int e;cin>>e;tape[t][e/n]|=bit(e%n);}cin>>src[t];
  }
  if(rate!=4)continue;
  songs++;
  for(string arm:{"cueConfirm","missConfirm","absentConfirm"}){
   Graph g[10]{};
   // 8 and 9 are temporal switches between existing treatments, only for the evaluator.
   const vector<int> modes={0,2,5,6,7,8,9};
   for(int lap=1;lap<=3;lap++){
    B prev=0;Row rows[10]{};
    for(int t=0;t<T;t++){
     const R&i=tape[t];B dst=0;for(int b=0;b<n;b++)dst|=i[b];
     auto ref=view(g[0],prev,i),six=view(g[6],prev,i);
     for(auto k:modes){
      auto &a=g[k];auto &s=rows[k];
      if(dst){
       auto v=view(a,prev,i);int m=min(ref.n,v.n);
       int budget=min(v.n,six.n);s.eq6+=budget*v.h*v.inv;s.ref6+=budget*six.h*six.inv;
       s.candidates+=v.n;s.hits+=v.h;s.one+=v.h*v.inv;
       s.same+=m*v.h*v.inv;s.base+=m*ref.h*ref.inv;
       s.sizePart+=.5*(v.h+ref.h)*(v.inv-ref.inv);
       s.hitPart+=.5*(v.inv+ref.inv)*(v.h-ref.h);
      }
      int mode=k==8?(dst?6:2):k==9?(dst?2:6):k;
      auto old=a;
      for(int b=0;b<n;b++){
       B all=0;
       EACH(c,a.g[b]){
        B valid=((a.f[b]&bit(c))?(a.g[c]^a.f[c]):a.f[c])&~bit(b);
        s.triangles+=pc(valid);all|=valid;
       }
       s.P+=pc(all);s.births+=pc(all&~(i[b]|a.g[b]));
      }
      auto d=step60(a,n,i,arm,mode);
      int z=0;R w{};
      if(mode!=0)w=old.infer({n,8,4,true,World});
      for(int b=0;b<n;b++){
       z+=pc(a.g[b]);s.F+=pc(a.f[b]);s.up+=pc(d.promote[b]);s.down+=pc(d.demote[b]);
       if(mode==0)continue;
       B would=w[b]&a.derived[b]&~a.longer[b];
       B lost=would&~a.f[b];
       B expected=(mode==2||(dst&bit(b)))?(mode==7?would:would&old.g[b]):0;
       // a demoted C has just become D, so old-D gates never include that edge.
       if(mode==7)expected&=~old.longer[b];
       else expected&=old.derived[b]&~old.longer[b];
       assert(lost==expected);
       s.drop+=pc(lost&old.g[b]);s.silent+=dst?0:pc(lost&old.g[b]);s.fresh+=pc(lost&~old.g[b]);
      }
      // Paired one-beat interventions at fixed mode-6 prefix. Outcomes measured only on the following beat.
      if(k==6&&t+1<T){
       auto left=a.infer({n,8,4,true,World});
       for(int alt:{0,2,7}){
        Graph h=old;step60(h,n,i,arm,alt);
        assert(a.g==h.g && a.longer==h.longer && a.derived==h.derived && !memcmp(a.life,h.life,sizeof a.life));
        auto right=h.infer({n,8,4,true,World});
        for(int b=0;b<n;b++){
         auto &r=rows[alt];B absent=~(a.g[b]|tape[t+1][b]);
         r.deltaF+=pc(h.f[b]^a.f[b]);
         r.only6+=pc(left[b]&~right[b]);r.onlyAlt+=pc(right[b]&~left[b]);
         r.leftNew+=pc(left[b]&~right[b]&absent);r.rightNew+=pc(right[b]&~left[b]&absent);
        }
       }
      }
      s.G+=z;s.full+=z==n*(n-1);
     }
     if(src[t])prev=src[t];
    }
    for(auto k:modes){
     auto &s=rows[k];assert(abs(s.one-rows[0].one-s.sizePart-s.hitPart)<1e-8);
     cout<<id<<','<<lap<<','<<arm<<','<<k<<','<<s.candidates<<','<<s.hits<<','<<s.one<<','<<s.same<<','<<s.base<<','<<s.sizePart<<','<<s.hitPart<<','<<s.full<<','<<s.G<<','<<s.F<<','<<s.drop<<','<<s.silent<<','<<s.fresh<<','<<s.up<<','<<s.down<<','<<s.eq6<<','<<s.ref6<<','<<s.triangles<<','<<s.P<<','<<s.births<<','<<s.deltaF<<','<<s.only6<<','<<s.onlyAlt<<','<<s.leftNew<<','<<s.rightNew<<'\n';
    }
   }
  }
 }
 assert(songs==60);
}
