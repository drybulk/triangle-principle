#include "core.hpp"
int main(){
 int id,n,t;
 cout<<"song,bi,k,lap,rows,target,positive,tp,fp,fn,exact,up,down,read,fire,fullPool,blocked,peak,lostTP,removedFP\n";
 while(cin>>id>>n>>t){
  assert(n<48);vector<B> notes(t);for(auto&x:notes)cin>>x;
  for(int bi:{0,1})for(int k=0;k<=3;k++){
   const string law=k==1?"missConfirm":"sufficient";
   Kernel q{n,7,law,k==3,k==3};G g;
   for(int lap=1;lap<=3;lap++){
    Count c;int total=0,pos=0,tp=0,exact=0,full=0,skip=0,peak=0,oldOnly=0,newOnly=0;
    for(int l=0;l<t;l++){
     Rows i{};i[0]=notes[l];if(bi)EACH(j,notes[l])i[j]=1;
     if(l){
      B y=(k?q.predict(g):g.infer({48,8,4,true,wide::World}))[0]&mask(n);
      pos+=pc(y);total+=pc(i[0]);tp+=pc(i[0]&y);exact+=i[0]==y;
      if(k==3){
       B old=Kernel{n,7,law,false,false}.predict(g)[0]&mask(n);
       oldOnly+=pc(old&~y&i[0]);newOnly+=pc(old&~y&~i[0]);
      }
     }
     int was=c.fire;q.tick(g,i,k!=0,c);
     int m=pc(used(g,48)&~mask(n));peak=max(peak,m);full+=m==48-n;
     skip+=pc(i[0])>=2&&c.fire==was;
    }
    cout<<id<<','<<bi<<','<<k<<','<<lap<<','<<t-1<<','<<total<<','<<pos<<','<<tp<<','<<pos-tp<<','<<total-tp<<','<<exact<<','<<c.up<<','<<c.down<<','<<c.readC<<','<<c.fire<<','<<full<<','<<skip<<','<<peak<<','<<oldOnly<<','<<newOnly<<'\n';
   }
  }
 }
}
