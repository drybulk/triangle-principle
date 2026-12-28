#include "../052/test.hpp"
// All bipartitions up to exchange of the two idle symbols. U is anchored to 0.
int main(){
 ofstream o("hub.csv"),r("hub_case.csv");
 o<<"arm,mask,at7,trials,clean,xy,added,contrast,clean_union,up,down,distinct,good_pair\n";
 r<<"arm,mask,idle_z,U_z,V_z,idle_w,U_w,V_w\n";
 for(int m=0;m<32;m++){
  auto hub=[&](int k){return k>=2&&(m&(1<<(k-2)))?7:0;};
  string names;for(int j=2;j<=6;j++)if(hub(j))names+="0UVxyzw"[j];
  auto pulse=[&](B prev,B now){
    R i{};EACH(j,prev^now){if(now&bit(j))i[hub(j)]|=bit(j);else i[j]|=bit(hub(j));}
    if(!m)assert(i==edges(prev,now,false));
    return i;
  };
  for(string a:{"pin","cueConfirm","missConfirm","absentConfirm"}){
   int c=0,x=0,d=0,t=0,h=0,up=0,down=0,distinct=0,good=0,total=0;
   for(string noise:{"none","early","locked"})for(int lag:{0,1,2})for(int gap:{5,9,17})for(int laps:{1,4}){
    Order order{0,1,2,3};
    do{
     Case z{noise,lag,gap,laps,order};Graph g;B prev=0;
     for(B now:z.tape()){
       auto delta=step52(g,n,pulse(prev,now),a);prev=now;
       up+=size51(delta.promote);down+=size51(delta.demote);
     }
     wait51(g,a);total++;
     good+=bool((g.g[1]&8)&&(g.g[2]&16));
     bool key=z.id()=="early,1,9,4,s0123";
     if(key)r<<a<<','<<m;
     int clean=1,xy=1,added=1,contrast=1,any=1,diff=1;
     for(B bg:noise=="early"&&lag?vector<B>{32,64}:vector<B>{0}){
       B p[3]{},q[3]{};
       for(int j=0;j<3;j++){
          auto f=g;B now=bg|(j?bit(j):0);
          if(lag)step52(f,n,pulse(0,now),a);
          if(lag==2)step52(f,n,pulse(now,0),a);
          R pred=f.infer(law);
          for(int k=3;k<=6;k++)p[j]|=pred[hub(k)]&bit(k);
          q[j]=(pred[0]|pred[7])&S;
          if(key)r<<','<<(p[j]>>3);
       }
       auto ok=[](B u,B v){return u==8&&v==16;};
       clean&=ok(p[1],p[2]);xy&=ok(p[1]&24,p[2]&24);
       added&=ok(p[1]&~p[0],p[2]&~p[0]);contrast&=ok(p[1]&~p[2],p[2]&~p[1]);
       any&=ok(q[1],q[2]);diff&=p[1]!=p[2];
       if(m==30)assert(p[1]==p[0]&&p[2]==p[0]);
     }
     if(key)r<<'\n';
     if(!m){Probe p(g,a,z);assert(clean==p.clean&&xy==p.xy&&added==p.added&&contrast==p.contrast);}
     c+=clean;x+=xy;d+=added;t+=contrast;h+=any;distinct+=diff;
    }while(next_permutation(order.begin(),order.end()));
   }
   o<<a<<','<<m<<','<<names<<','<<total<<','<<c<<','<<x<<','<<d<<','<<t<<','<<h<<','<<up<<','<<down<<','<<distinct<<','<<good<<endl;
  }
 }
}
