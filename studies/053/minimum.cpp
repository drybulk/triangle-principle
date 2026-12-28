#define MIN_READ
#include "read.cpp"
}
// Shortest paths on time-indexed complete states, observer side only.
// Node 7 and above never occur on this tape.
using Path=pair<int,string>;
Graph decode(const string&s){
 Graph g;int i=0;
 for(int u=0;u<7;u++){
   for(auto p:{&g.g[u],&g.f[u],&g.longer[u],&g.derived[u]})*p=(unsigned char)s[i++];
   for(int j=0;j<7;j++)g.life[u][j]=s[i++];
 }
 return g;
}
int main(int argc,char**argv){
 int budget=stoi(argv[1]),start=stoi(argv[2]);
 string mode=argv[3];
 unordered_map<string,Path> states,next;
 states[key(Graph{})]={0,""};
 B prior=0;
 int t=0;
 for(B now:scene53.tape()){
   R i=edges(prior,now,false);prior=now;
   next.clear();
   for(auto&[s,path]:states){
     Graph g=decode(s);
     B valid=t>=start?(g.longer[0]&~g.derived[0]&S):0;
     for(B mask=valid;;mask=(mask-1)&valid){
       int cost=path.first+countB(mask);
       if(cost<=budget){
         Graph h=g;Stats stat;
         if(mask)tick(h,i,mask,mode,stat);else step52(h,n,i,arm);
         auto k=key(h);
         assert(same(decode(k),h));
         Path candidate{cost,path.second+(mask?to_string(t)+"."+to_string(mask>>3)+"_":"")};
         auto it=next.find(k);
         if(it==next.end()||candidate<it->second)next[k]=candidate;
       }
       if(!mask)break;
     }
   }
   states.swap(next);cerr<<t++<<' '<<states.size()<<endl;
 }
 Path best{budget+1,""},strict=best,fixed=best;
 for(auto&[s,path]:states){
    Graph g=decode(s);wait51(g,arm);
    if((g.longer[0]&~g.derived[0]&S)!=S)continue;
    Probe p(g,arm,scene53);
    if(p.clean)best=min(best,path);
    if(p.masks=="0:1:2/0:1:2"){
       strict=min(strict,path);
       auto h=g;step52(h,n,{},arm);
       if(same(h,g))fixed=min(fixed,path);
    }
 }
 cout<<mode<<','<<start<<','<<budget<<','<<states.size();
 for(auto path:{best,strict,fixed})cout<<','<<(path.first>budget?-1:path.first)<<','<<path.second;
 cout<<endl;
}
