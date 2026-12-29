#include "../061/audit.hpp"
#include "policy.hpp"
bool eq(const Graph&a,const Graph&b){return !memcmp(&a,&b,sizeof a);}
Delta50 advance64(Graph&g,int m,int k,B x,bool on=true){
 return step64(g,39,pulse(x),"missConfirm",10*k+m,on);
}
int diff(const R&a,const R&b){int z=0;for(int j=0;j<39;j++)z+=pc(a[j]^b[j]);return z;}
int main(){
 ofstream p("phase.csv"),b("trace.csv"),r("replay.csv"),u("guard.csv");
 p<<"mode,t,pivotal,early,blocked,input,late0,lateA,lateB,sequential0,sequentialA,sequentialB\n";
 b<<"mode,t,scope,uses,sole,existing,existingF,newG,afterF,afterG,afterAll,proposalChange\n";
 r<<"mode,k,prom45,early45,empty45,sense45,held45,read45,pivotal45,match4,firstDiff,changes,emptyDrop,otherDrop\n";
 u<<"mode,rollback,neutralA,activeA,neutralB,activeB,forcedEqual,ABsame\n";
 for(int m:{6,7}){
  auto xs=load("../061/raw/M"+to_string(m)+"absentConfirmON-"+(m==6?"4":"3")+".csv");
  assert(xs.size()==36000);
  Graph g,run[3],base;
  struct Stats{long prom=0,early=0,empty=0,sense=0,held=0,read=0,pivot=0,match=0,first=-1,changed=0,ed=0,od=0;};
  Stats z[3];int active[3]{},neutral[3]{},forced=0,sameAB=0;
  for(int t=0;t<36000;t++){
   auto [x,a,j]=xs[t];B cmd=bit(a);assert(cmd);
   for(B y:{x,cmd}){
    auto h=base;step52(h,39,pulse(y),"missConfirm");stepG(base,y,0,"missConfirm");assert(eq(h,base));
    for(int k=0;k<3;k++){
     auto &h=run[k];auto &s=z[k];auto off=h;
     auto d=advance64(h,m,k,y);
     if(k){
      advance64(off,m,k,y,false);
      bool hit=!y&&d.demote!=R{};
      assert(hit!=eq(off,h));
      (hit?active[k]:neutral[k])++;
     }
     s.prom+=!!(d.promote[4]&32);
     if(d.demote[4]&32)(y==cmd?s.early:y?s.sense:s.empty)++;
     (y?s.od:s.ed)+=diff(d.demote,{});
     if(y==x){
      auto v=vote(h,j);
      s.held+=has(h);s.read+=openC(h);s.pivot+=openC(h)&&v.pick!=vote(h,j,true).pick;
      s.match+=v.pick==4&&a==4;
      if(v.pick!=a){s.changed++;if(s.first<0)s.first=t;}
     }
    }
    auto tmp=run[2];tmp.life[0][0]=0;assert(eq(tmp,run[1]));sameAB++;
    if(y==cmd)assert(eq(run[1],run[2]));
   }
   stepG(g,x,m);auto pre=g;assert(vote(pre,j).pick==a);
   stepG(g,cmd,m);if(!openC(pre)||t==35999)continue;
   B y=xs[t+1].x;assert(a==4&&!(y&32));
   bool pivot=vote(pre,j,true).pick!=a;
   int early=-1,late[3],seq[3];
   for(int k=0;k<3;k++){
    auto h=pre;advance64(h,m,k,cmd);
    if(!k)early=!has(h);
    assert(early==!has(h));
    advance64(h,m,k,y);seq[k]=!has(h);
    auto l=g;advance64(l,m,k,y);late[k]=!has(l);
    assert(seq[k]==(early||late[k]));
   }
   p<<m<<','<<t<<','<<pivot<<','<<early<<','<<!openC(g)<<','<<bool(y);
   for(int a:late)p<<','<<a;
   for(int a:seq)p<<','<<a;
   p<<'\n';
   if(!pivot)continue;
   auto test=pre;vote(test,j,true);stepG(test,cmd,m);assert(eq(test,g));forced++;
   auto post=g;stepG(post,y,m);stepG(test,y,m);assert(eq(post,test));
   // Only contributions ending in 5 are cut. I at this write contains
   // no such conclusion, so sole/absent credit on observed edges is intact.
   for(int all:{0,1,2}){
    Graph h=g;int count=0,sole=0,old=0,oldF=0;
    for(int v=0;v<39;v++)if((all!=2||(pre.g[v]&32))&&(all||!v)&&v!=5&&(pre.f[v]&16)){
     B w=via(pre,v,5);assert(w&16);count++;
     if(w!=16)continue;
     sole++;
     if(pre.g[v]&32){old++;oldF+=!!(h.f[v]&32);}
     else{h.g[v]&=~B(32);h.derived[v]&=~B(32);h.life[v][5]=0;}
     h.f[v]&=~B(32);
    }
    int fresh=diff(g.g,h.g);
    assert(fresh==sole-old);
    stepG(h,y,m);
    int next=xs[t+1].tie0;
    b<<m<<','<<t<<','<<all<<','<<count<<','<<sole<<','<<old<<','<<oldF<<','<<fresh<<','<<diff(h.f,post.f)<<','<<diff(h.g,post.g)<<','<<!eq(h,post)<<','<<(vote(h,next).pick!=vote(post,next).pick)<<'\n';
   }
  }
  for(int k=0;k<3;k++){
   auto s=z[k];
   r<<m<<','<<k<<','<<s.prom<<','<<s.early<<','<<s.empty<<','<<s.sense<<','<<s.held<<','<<s.read<<','<<s.pivot<<','<<s.match<<','<<s.first<<','<<s.changed<<','<<s.ed<<','<<s.od<<'\n';
  }
  u<<m<<",72000,"<<neutral[1]<<','<<active[1]<<','<<neutral[2]<<','<<active[2]<<','<<forced<<','<<sameAB<<'\n';
 }
}
