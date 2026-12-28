#define MIN_READ
#include "read.cpp"
}
int main(){
 ofstream o("pair.csv"),q("final.csv");
 o<<"mask,first,second,lostP,deltaUp,deltaDown,Lfinal,masks,fixed\n";
 q<<"pair,hide13,hide43,masks\n";
 for(int j=0;j<4;j++){
   Graph g;int t=0;B prev=0;Stats z;
   for(B now:scene53.tape()){
     auto i=edges(prev,now,false);
     B m=((t==100&&(j&1))||(t==111&&(j&2)))?16:0;
     if(t>=92)assert((g.longer[0]&~g.derived[0]&S)==S);
     tick(g,i,m,"Ponly",z);prev=now;t++;
   }
   wait51(g,arm);Graph h=g;step52(h,n,{},arm);
   Probe p(g,arm,scene53);
   o<<j<<','<<z.first<<','<<z.second<<','<<z.lostP<<','<<z.deltaUp<<','<<z.deltaDown<<','<<((g.longer[0]&~g.derived[0]&S)>>3)<<','<<p.masks<<','<<same(g,h)<<'\n';
   assert((p.clean==1)==(j==3));
   for(int mask=0;mask<4;mask++){
      q<<j<<','<<(mask&1)<<','<<(mask>>1)<<',';
      for(B bg:{32,64})for(B a:{0,2,4}){
        h=g;step52(h,n,edges(0,bg|a,false),arm);
        auto f=h;
        for(int k:{1,4})if(mask&(k==1?1:2)){f.g[k]&=~bit(3);f.f[k]&=~bit(3);}
        q<<((f.infer(law)[0]&S)>>3)<<';';
      }
      q<<'\n';
   }
 }
}
