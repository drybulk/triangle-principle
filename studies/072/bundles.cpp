#include "core.hpp"
int main(){
 int id,n,t;
 cout<<"song,gate,legacy,lap,rows,target,positive,tp,fp,fn,exact,up,down,read,fire,fullPool,blocked,peak,lostTP,removedFP,evict,denied,errors,refute,refuted,released\n";
 while(cin>>id>>n>>t){
  assert(n<48);vector<B> notes(t);for(auto&x:notes)cin>>x;
  for(int gate:{1,4,5})for(int legacy:{0,1})for(int refute:{0,1}){
   const string law="sufficient";
   Kernel q{n,7,law,gate,legacy,refute};G g;
   for(int lap=1;lap<=3;lap++){
    Count c;int total=0,pos=0,tp=0,exact=0,full=0,skip=0,peak=0,oldOnly=0,newOnly=0;
    for(int l=0;l<t;l++){
     Rows i{};i[0]=notes[l];EACH(j,notes[l])i[j]=1;
     if(l){
      B y=q.predict(g)[0]&mask(n);
      pos+=pc(y);total+=pc(i[0]);tp+=pc(i[0]&y);exact+=i[0]==y;
      {
       B old=0;
       EACH(b,g.g[0])old|=((g.f[0]&bit(b))?g.g[b]^g.f[b]:(b<n?g.f[b]:0));
       old&=mask(n)^1;assert(!(y&~old));
       oldOnly+=pc(old&~y&i[0]);newOnly+=pc(old&~y&~i[0]);
      }
     }
     int was=c.fire;q.tick(g,i,true,c);
     int m=pc(used(g,48)&~mask(n));peak=max(peak,m);full+=m==48-n;
     skip+=pc(i[0])>=2&&c.fire==was;
    }
    cout<<id<<','<<gate<<','<<legacy<<','<<lap<<','<<t-1<<','<<total<<','<<pos<<','<<tp<<','<<pos-tp<<','<<total-tp<<','<<exact<<','<<c.up<<','<<c.down<<','<<c.readC<<','<<c.fire<<','<<full<<','<<skip<<','<<peak<<','<<oldOnly<<','<<newOnly<<','<<c.evict<<','<<c.denied<<','<<c.errors<<','<<refute<<','<<c.refuted<<','<<c.released<<'\n';
   }
  }
 }
}
