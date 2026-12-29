#include "fold.hpp"
int choice(int tab,int s){return ((tab>>(2*s))&3)==2;}// tie -> a0
void audit(int m,int k,int link,int delay,string history){
 const string arm="absentConfirm";
 Core q{6,m,k,arm};G g;int t=0;
 auto act=[&](int j){
   Rows i=pulses(bit(1+j%2));if(link)i[3+j/2]|=bit(1+j%2);return i;
 };
 for(char ch:history){
  int j=ch-'0';q.tick(g,pulses(bit(3+j/2)));q.tick(g,act(j));
  q.tick(g,pulses(((t++<32?9:6)&bit(j))?32:0));
  for(int i=0;i<delay;i++)q.tick(g,{});
 }
 int full=0,cut=0,native=0;
 B ids[4]{},confirmed[4]{},previous[4]{};
 for(int j=0;j<4;j++){
   int s=3+j/2,a=1+j%2;
   G h=g;q.tick(h,pulses(bit(s)));
   bool pr=false;for(int b:{1,2})pr|=quiet66(h,b,5)&&!!(h.longer[b]&32);
   if(quiet66(h,a,5)&&(!pr||(h.longer[a]&32)))native|=1<<j;
   previous[j]=h.g[s]&h.g[a]&~B(63);
   q.tick(h,act(j));
   if(!k){
     B via=path(h,s,5);G after=h;q.tick(after,{});
     if(path(after,0,5)&bit(s))full|=1<<j;
     if(via==bit(a)){
       ids[j]=via;
       after.f[s]&=~B(32);
       if(!(h.g[s]&32)){after.g[s]&=~B(32);after.derived[s]&=~B(32);after.life[s][5]=0;}
     }
     if(path(after,0,5)&bit(s))cut|=1<<j;
   }else{
     ids[j]=join66(h,s,a,5,~B(63));if(ids[j])full|=1<<j;
     EACH(b,ids[j])if(h.longer[b]&32)confirmed[j]|=bit(b);
     // Remove exactly one shared read for this candidate.
     if(pc(ids[j])>1)cut|=1<<j;
   }
 }
 assert(full==9);
 int changed=0;
 for(int j=0;j<4;j++){
   int counter=(full&~(1<<j))|(cut&(1<<j));
   changed+=choice(full,j/2)!=choice(counter,j/2);
   cout<<k<<','<<history<<','<<j<<','<<native<<','<<full<<','<<counter<<','<<ids[j]<<','<<previous[j]<<','<<confirmed[j]<<','<<choice(full,j/2)<<','<<choice(counter,j/2)<<'\n';
 }
 assert(changed);
}
int main(){
 cout<<"kind,history,cell,native,proposal,singleCut,pathBits,priorCommon,confirmed,pick,after\n";
 audit(7,0,0,1,"3210130");audit(6,1,1,4,"123021");
}
