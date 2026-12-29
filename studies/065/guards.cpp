#define NO_MAIN
#include "world.cpp"
int main(){
 cout<<"mode,law,prefixEqual,missingNoLink,linkChanges,sameSenseOmitted,holdChanges,noStep,emptyStepsChanged,rollback\n";
 for(int m:{6,7})for(string law:{"missConfirm","absentConfirm"}){
  int prefix=0,neutral=0,direct=0,omit=0,held=0,freeze=0,run=0,back=0;
  for(int ph:{0,1,2}){
   Config q{m,ph,0,law,'P'},other{m,ph,1,law,'P'};
   Graph g,g0,clone;
   int prev=0;
   auto step=[&](const R&i){
    auto u=g0;step52(u,6,i,law);step60(g0,6,i,law,0);assert(equalG(u,g0));back++;
    q.tick(g,i);
   };
   mt19937 rng(19);
   for(int t=0;t<256;t++){
    int j=rng()%4,s=3+j/2,a=1+j%2,v=q.visible(s,prev);
    if(ph!=1)step(pulse(!ph&&v?bit(v):0));
    auto h=g;other.tick(h,other.action(v,a));
    step(q.action(v,a));
    if(!v){
     assert(equalG(g,h)&&q.probe(g,s)==q.probe(h,s));neutral++;
    }else direct+=!equalG(g,h);
    step(pulse(j==3?32:0));
    auto idle=g,w=g,u=g;
    for(int k=0;k<16;k++){
      // An unchanged sampled state and an unsampled interval both send no pulse.
      q.tick(u,pulse(q.visible(s,s)?bit(s):0));
      q.tick(w,pulse(bit(s)));
      step({});assert(equalG(u,g));omit++;held+=!equalG(g,w);run+=!equalG(g,idle);
    }
    // World-only waiting carries no engine invocation.
    for(int delay:{1,4,16}){
     clone=idle;for(int k=0;k<delay;k++){}assert(equalG(idle,clone)&&q.probe(idle,s)==q.probe(clone,s));freeze++;
    }
    auto x=g;auto p=q.probe(g,s);assert(equalG(x,g)&&p==q.probe(x,s));prefix++;
    prev=s;
   }
  }
  assert(neutral&&direct&&held&&run);
  cout<<m<<','<<law<<','<<prefix<<','<<neutral<<','<<direct<<','<<omit<<','<<held<<','<<freeze<<','<<run<<','<<back<<'\n';
 }
}
