#include "core.hpp"
// Observer: follow an uninterrupted slot with identical non-hub inputs and outlet.
int main(){
 int id,n,t;const string law="sufficient";
 cout<<"song,gate,missed,nextHit,nextMiss,censored,promoted,essential\n";
 while(cin>>id>>n>>t){
  vector<B>x(t);for(auto&b:x)cin>>b;
  for(int gate:{1,4,5}){
   G g;Count c;Kernel q{n,7,law,gate,0,0};B pool=mask(48)^mask(n),pending[48]{},marked[48]{};
   int missed=0,hits=0,miss=0,prom=0,needed=0;
   auto parents=[&](int m){B z=0;for(int j=1;j<n;j++)if(g.g[j]&bit(m))z|=bit(j);return z;};
   for(int lap=1;lap<=3;lap++)for(auto y:x){
    B before[48]{},tested[48]{},later[48]{};
    EACH(m,pool){
     before[m]=parents(m);
     if(lap<3||!(g.f[0]&bit(m)))continue;
     B D=g.g[m]&~(g.longer[m]|g.f[m])&mask(n)&~B(1);
     tested[m]=D&~y;later[m]=D&y&pending[m];
     hits+=pc(later[m]);miss+=pc(tested[m]&pending[m]);missed+=pc(tested[m]);
     pending[m]=(pending[m]&~D)|tested[m];marked[m]|=tested[m];
     EACH(z,later[m]){G a=g;a.g[m]&=~bit(z);needed+=!(q.predict(a)[0]&bit(z));}
    }
    q.tick(g,pulses(y),true,c);
    EACH(m,pool){
     if(!before[m]||before[m]!=parents(m)){marked[m]=pending[m]=0;continue;}
     prom+=pc(marked[m]&g.longer[m]);
     B live=g.g[m]&~(g.longer[m]|g.f[m]);marked[m]&=live;pending[m]&=live;
    }
   }
   cout<<id<<','<<gate<<','<<missed<<','<<hits<<','<<miss<<','<<missed-hits-miss<<','<<prom<<','<<needed<<'\n';
  }
 }
}
