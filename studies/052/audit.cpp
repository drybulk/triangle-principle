#include "test.hpp"
int main(){
 ofstream o("restore.csv");
 o<<"tick,src,dst,masks,clean\n";
 Case z{"early",1,9,4,{0,1,2,3}};
 vector<R> obs;B prev=0;for(B x:z.tape()){obs.push_back(edges(prev,x,false));prev=x;}
 for(int t=-1;t<(int)obs.size();t++){
   Graph g;bool run=t<0;
   for(int j=0;j<(int)obs.size();j++){
     if(j==t){
       auto d=changes(project52(g),n,obs[j],true,false);
       for(int u=0;u<n;u++)EACH(v,d.demote[u]&~g.derived[u]){
         Graph h=g;h.derived[u]|=bit(v); // allow only this otherwise protected demotion
         for(int k=t;k<(int)obs.size();k++)step52(h,n,obs[k],"missC");
         wait51(h,"missC");Probe p(h,"missC",z);
         o<<t<<','<<u<<','<<v<<','<<p.masks<<','<<p.clean<<'\n';
       }
       break;
     }
     step52(g,n,obs[j],"missC");
   }
   if(run){wait51(g,"missC");Probe p(g,"missC",z);o<<"-1,-1,-1,"<<p.masks<<','<<p.clean<<'\n';}
 }
 for(string rule:{"miss","absent"}){
  int diffup=0,diffdown=0;
  for(string noise:{"early","locked","none"})for(int l=0;l<3;l++)for(int gap:{5,9,17})for(int laps:{1,4}){
   Order r{0,1,2,3};
   do{
    Graph pin,cue,up,down,u2,d2,repeat,control;
    B b=0;bool x=false,y=false;
    for(B v:Case{noise,l,gap,laps,r}.tape()){
     R i=edges(b,v,false);b=v;
     step50(pin,n,i,"pin");step50(cue,n,i,"cue");
     step52(up,n,i,rule+"C",false,true);step52(down,n,i,rule+"C",true,false);
     step52(repeat,n,i,"cueC",false,false);step52(control,n,i,"cueC");
     assert(same(up,repeat)&&same(down,control));
     step52(u2,n,i,rule+"Confirm",false,true);step52(d2,n,i,rule+"Confirm",true,false);
     assert(same(project52(u2),pin)&&same(project52(d2),cue));
     x|=!same(project52(up),pin);y|=!same(project52(down),cue);
    }
    diffup+=x;diffdown+=y;
   }while(next_permutation(r.begin(),r.end()));
  }
  cout<<rule<<" differs from old pin / cue: "<<diffup<<" / "<<diffdown<<"\n";
 }
}
