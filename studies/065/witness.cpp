#define NO_MAIN
#include "world.cpp"
int main(){
 cout<<"mode,law,phase,link,obs,wait,drift,view,mask,seed,t,history\n";
 for(int m:{6,7})for(int ph:{0,1})for(int link:{0,1}){
 Config q{m,ph,link,"absentConfirm",'N'};
 set<pair<int,int>> got;
 for(int l=1;l<=6;l++){
  for(int mask=0;mask<(1<<(2*l));mask++){
   string prefix;Graph g;
   for(int i=l-1;i>=0;i--){
    int j=(mask>>(2*i))&3;prefix+='0'+j;
    if(ph==0)q.tick(g,pulse(bit(3+j/2)));
    q.tick(g,q.action(3+j/2,1+j%2));q.tick(g,pulse(j==3?32:0));q.tick(g,{});
   }
   auto res=q.probe(g,0);
   for(int i=0;i<=3;i++)if((res[i]==8||res[i]==9)&&got.emplace(i,res[i]).second)
    cout<<m<<",absentConfirm,"<<ph<<','<<link<<",N,1,3,"<<names[i]<<','<<res[i]<<",0,"<<l<<','<<prefix<<'\n';
  }
 }
 }
}
