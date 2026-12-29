#define NO_MAIN
#include "world.cpp"
int main(){
 cout<<"history,s,a,vote,Fsa,quietAfterS,pivotsToAY,afterW,source10,actualP,afterC\n";
 Config q{7,0,0,"absentConfirm",'N'};
 for(string x:{"131","1033","3"}){
  Graph g;
  for(char ch:x){
    int j=ch-'0';q.tick(g,pulse(bit(3+j/2)));q.tick(g,pulse(bit(1+j%2)));
    q.tick(g,pulse(j==3?32:0));q.tick(g,{});
  }
  auto p=q.probe(g,0);
  if(x=="131")assert(p[1]==8);
  if(x=="1033")assert(p[1]==9);
  if(x=="3")assert(p[2]==8);
  for(int j=0;j<4;j++){
   int a=1+j%2,s=3+j/2;auto h=g;q.tick(h,pulse(bit(s)));B v=via(h,a,5);
   cout<<x<<','<<s-3<<','<<a-1<<','<<!!(p[0]&bit(j))<<','<<!!(h.f[s]&bit(a))<<','<<quiet(h,a)<<','<<v;
   q.tick(h,pulse(bit(a)));
   cout<<','<<quiet(h,a)<<','<<!!(p[2]&bit(j))<<','<<!!via(h,0,5)<<','<<c(h,a)<<'\n';
  }
 }
 // A valid state is not necessarily reachable under the AND curriculum.
 // Both quiet C votes. The matching sensory row can demote the opposite one.
 Graph h;
 for(int a:{1,2}){
   h.g[a]=h.derived[a]=h.longer[a]=32;h.life[a][5]=32;
   int b=5-a;h.g[b]=h.f[b]=bit(a);h.life[b][a]=8;
 }
 q.law="missConfirm";assert(q.probe(h,0)[0]==9);
}
