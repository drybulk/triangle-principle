// Same one-factor margins, different pairing. Query before revealing y.
#define NO_MAIN
#include "world.cpp"
int main(){
 cout<<"mode,law,phase,link,wait,view,half,n,hit,reverse,stable,endExact\n";
 for(int m:{6,7})for(string law:{"missConfirm","absentConfirm"})for(int ph:{0,1,2})for(int link:{0,1})for(int delay:{1,4,16}){
   Config q{m,ph,link,law,'N'};
   struct Count{int hit=0,rev=0,stable=0,end=0;};
   Count r[2][6]{};
   for(int seed=0;seed<24;seed++){
    mt19937 rng(45100+seed);
    int arr[4];
    Graph g;int streak[6]{};
    for(int t=0;t<64;t++){
     if(t%4==0){
      iota(arr,arr+4,0);for(int j=3;j>0;j--)swap(arr[j],arr[rng()%(j+1)]);
     }
     int j=arr[t%4],h=t/32,s=3+j/2,a=1+j%2,target=h?6:9;
     auto p=q.probe(g,0);
     for(int k=0;k<6;k++){
      auto &z=r[h][k];
      if(t%32==0)streak[k]=0;
      if(p[k]==target){z.hit++;streak[k]++;}
      else streak[k]=0;
      z.rev+=p[k]==(15^target);
      z.stable+=streak[k]==4;
      z.end+=(t%32==31&&p[k]==target);
     }
     if(ph!=1)q.tick(g,pulse(ph==0?bit(s):0));
     q.tick(g,q.action(s,a));q.tick(g,pulse(target&bit(j)?Y:0));
     for(int d=0;d<delay;d++)q.tick(g,{});
    }
   }
   for(int k=0;k<6;k++)for(int h=0;h<2;h++){
    auto &z=r[h][k];
    cout<<m<<','<<law<<','<<ph<<','<<link<<','<<delay<<','<<names[k]<<','<<h<<",768,"<<z.hit<<','<<z.rev<<','<<z.stable<<','<<z.end<<'\n';
   }
 }
}
