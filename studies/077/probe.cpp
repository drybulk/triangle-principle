#include <bits/stdc++.h>
#include "core.hpp"
#include "variant.hpp"
using namespace std;
#include "tape.hpp"
constexpr int n=11,L=20;
bool covers(const Graph& g,int m,int j){return g.e[1+j%2][m]&&g.e[3+j/2][m];}
bool spurious(const Graph& g,int m){return !covers(g,m,1)&&!covers(g,m,2);}
int width(const Graph& g,int m){int k=0;for(int x=1;x<n;x++)k+=bool(g.e[x][m]);return k;}
struct I{bool a[48]{};};
int main(){
 auto marks=[](const Graph& g,int m){
  string v;for(int x=1;x<n;x++)if(g.e[x][m])v+=(v.empty()?"":"+")+to_string(x);return v;
 };
 ofstream loss("loss.csv");
 loss<<"rule,world,seed,t,parent,child,width,first,last,hits,jFirst,jNow,firstTogether,sameParentNow,firmParent,childSet,parentSet,skippedNeg,otherActive,nextWrong,prevented,caused\n";
 cout<<"r,world,seed,fp,fn,trialActive,trialOnly,singleOnly,directActive,firmActive,full,spuriousTrialSlotTicks,singleTrialSlotTicks,blocked,blockedWithFalse,blockedTrueY,blockedTrueWithFalse,clearedY,invalidChild,validLost,singleLost,noSupport,wrongBackground\n";
 for(int world:{0,2,5})for(int r:{3,4,13,14,23,24,33,34})for(int seed=0;seed<24;seed++){
  Tape tape(seed);Variant g;I a[1072][3];int j[1072];bool y[1072];
  int fp=0,fn=0,tr=0,only=0,single=0,dr=0,fr=0,full=0,pressure=0,one=0,blocked=0,bad=0,bt=0,btb=0,cy=0,ic=0,vl=0,sl=0,ns=0,wb=0;
  for(int arm:{0,1}){
   mt19937 noise(6100+seed+arm*100),extra(87000+seed+arm*100);
   for(int t=0;t<(arm?1072:32);t++){
    j[t]=tape.v[arm*32+t%32];y[t]=(arm?6:9)&(1<<j[t]);bool u=noise()%2;
    int bg=world==5?1<<(extra()%3):7;
    for(int ph=0;ph<3;ph++){
     a[t][ph]=I{};auto q=a[t][ph].a;
     if(!ph)q[1+j[t]%2]=q[3+j[t]/2]=true;
     q[5]=ph==1&&y[t];q[6]=ph||u;q[7]=ph!=1||u;
     for(int k=0;k<3;k++)q[k+8]=world==5?(!ph&&(bg&(1<<k))):true;
     if(world==2&&ph==1)q[1+j[t]%2]=true;
     if(!arm)g.tick(0,n,L,q,r);
    }
   }
  }
  int start[L]{},hits[L]{},firstPair[L]{},serial[L]{},same[L][L]{};
  for(int t=0;t<1056;t++)for(int ph=0;ph<3;ph++){
   Variant old=g;
   bool replaced[L]{};
   struct Pair{int c,p;};vector<Pair> lost;

   if(ph==1&&y[t])for(int m=n;m<L;m++)if(old.e[m][5]&&old.fires(0,n,m)){
    if(!hits[m]){
     start[m]=t;firstPair[m]=j[t];
     for(int p=n;p<L;p++)same[m][p]=old.e[p][5]&&old.fires(0,n,p)?serial[p]+1:0;
    }
    hits[m]++;
   }
   g.tick(0,n,L,a[t][ph].a,r,[&](int z,int c,int p,bool mark,int ev){
    if(ev==1)replaced[p]=true;
    if(ev==2){
     if(z!=5)return;
     bool b=spurious(old,c),v=!spurious(old,p),s=width(old,c)==1;
     if(t>=32&&b&&v){
      assert(hits[c]>=(r>=20?2:1));
      lost.push_back({c,p});
     }
     if(t>=32){cy++;ic+=b;vl+=b&&v;sl+=b&&v&&s;}
    }
    if(ev<0&&t>=32){
     bool fake=false;for(int m=n;m<L;m++)fake|=g.e[m][5]==Graph::trial&&spurious(g,m);
     blocked++;bad+=fake;
     if(z==5){
      auto has=[&](int x){return mark?g.e[x][c]==Graph::firm:g.e[0][x]&&(c<0||g.e[x][c]);};
      if((has(1)&&has(4))||(has(2)&&has(3))){bt++;btb+=fake;}
     }
    }
   });
   for(auto [c,p]:lost){
    int skipped=0,other=0,next=0,prevented=0,caused=0;
    for(int d=start[c]+1;d<t;d++)skipped+=!y[d];
    for(int m=n;m<L;m++)if(m!=c&&old.e[m][5]&&old.fires(0,n,m))other++;
    if(r>=20){
     // Observer: delay only this child's entitlement for this hit.
     Variant wait=old,live=g;wait.e[c][5]=Graph::trial;
     wait.tick(0,n,L,a[t][ph].a,r);
     for(int k=3*t+2;k<=3*(t+16);k++){
      wait.tick(0,n,L,a[k/3][k%3].a,r);live.tick(0,n,L,a[k/3][k%3].a,r);
      if(k%3)continue;
      bool z=wait.predict(0,n,L,5),x=live.predict(0,n,L,5);
      if(x!=z){if(x==y[k/3])caused++;else prevented++;}
      if(!next&&x!=y[k/3])next=k/3-t;
     }
    }else next=prevented=caused=-1;
    loss<<r<<','<<world<<','<<seed<<','<<t<<','<<p<<','<<c<<','<<width(old,c)<<','<<start[c]<<','<<t<<','<<hits[c]<<','<<firstPair[c]<<','<<j[t]<<','<<(same[c][p]==serial[p]+1)<<','<<old.fires(0,n,p)<<','<<(old.e[p][5]==Graph::firm)<<','<<marks(old,c)<<','<<marks(old,p)<<','<<skipped<<','<<other<<','<<next<<','<<prevented<<','<<caused<<'\n';
   }
   for(int m=n;m<L;m++)if(replaced[m]||!g.e[m][5]){hits[m]=0;serial[m]++;}
   if(t<32)continue;
   int used=0;for(int m=n;m<L;m++){
    used+=bool(g.e[0][m]);if(g.e[m][5]==Graph::trial&&spurious(g,m)){pressure++;one+=width(g,m)==1;}
   }
   full+=used==9;
   if(ph)continue;
   bool out=g.predict(0,n,L,5);
   if(y[t]&&!out){
    fn++;bool role=false,mismatch=false;for(int m=n;m<L;m++)if(g.e[m][5]&&covers(g,m,j[t])){
     role=true;for(int x=8;x<=10;x++)mismatch|=g.e[x][m]&&!g.e[0][x];}
    ns+=!role;wb+=mismatch;
   }
   if(out&&!y[t]){
    fp++;bool active=false,firm=false,direct=false;Variant b=g,c=g;
    for(int x=1;x<n;x++)direct|=g.e[0][x]&&g.e[x][5]==Graph::link;
    for(int m=n;m<L;m++)if(g.e[m][5]&&g.fires(0,n,m)){
     if(g.e[m][5]==Graph::firm)firm=true;
     else{active=true;assert(spurious(g,m));b.clear(m);if(width(g,m)==1)c.clear(m);}
    }
    tr+=active;fr+=firm;dr+=direct;only+=!b.predict(0,n,L,5);single+=!c.predict(0,n,L,5);
   }
  }
  cout<<r;for(int k:{world,seed,fp,fn,tr,only,single,dr,fr,full,pressure,one,blocked,bad,bt,btb,cy,ic,vl,sl,ns,wb})cout<<','<<k;cout<<'\n';
 }
}
