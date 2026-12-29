#include "fold.hpp"
constexpr B Y=32,inner=(B(1)<<48)-64;
const string names[]={"vote","hub","source","outer","inner","confirmed","walk","cut"};
struct Test{
 Core q;int ph,link;char obs;
 int show(int s,int prev){return obs=='Z'||(obs=='P'&&prev==s)?0:s;}
 Rows action(int v,int a){
  auto i=pulses(bit(a)|(ph&&v?bit(v):0));if(link&&v)i[v]|=bit(a);return i;
 }
 int probe(const G&g,int prev,int tab[],bool full){
  int pivot=0;
  for(int s:{3,4}){
   int v=show(s,prev);G x=g;
   if(ph!=1)q.tick(x,pulses(!ph&&v?bit(v):0));
   bool pr=false;
   for(int a:{1,2})pr|=quiet66(x,a,5)&&bool(x.longer[a]&Y);
   for(int a:{1,2}){
    int z=1<<(2*(s-3)+a-1);
    if(quiet66(x,a,5)&&(!pr||(x.longer[a]&Y)))tab[0]|=z;
    G y=x;q.tick(y,action(v,a));
    if(quiet66(y,a,5))tab[1]|=z;
    if(!v)continue;
    if(quiet66(y,a,5)&&(y.f[s]&bit(a)))tab[2]|=z;
    if(join66(y,s,a,5,63&~(bit(s)|bit(a)|Y)))tab[3]|=z;
    B match=join66(y,s,a,5,inner);
    if(match)tab[4]|=z;
    EACH(m,match)if(y.longer[m]&Y)tab[5]|=z;
    if(pc(match)==1)pivot|=z;
    if(full){
     // s -> a -> y can contribute to s -> y, then 0 -> s -> y.
     B src=path(y,s,5);G h=y;q.tick(h,{});
     auto score=[&](G&u){return bool(path(u,0,5)&bit(s));};
     if(score(h))tab[6]|=z;
     if(src==bit(a)){
      h.f[s]&=~Y;
      if(!(y.g[s]&Y)){h.g[s]&=~Y;h.derived[s]&=~Y;h.life[s][5]=0;}
     }
     if(score(h))tab[7]|=z;
    }
   }
  }
  return pivot;
 }
};
struct Count{long n=0,truth=0,reverse=0,policy=0,opposite=0,unique=0,changed=0,streak=0,stable=0,both=0,ends=0,first=0,any=0,hit=0,falsePos=0;};
int main(int argc,char**argv){
 int m=atoi(argv[1]),kind=atoi(argv[3]);string law=argv[2];
 string base="tmp/"+to_string(m)+law+to_string(kind);
 ofstream out(base+".data"),meta(base+".meta"),examples(base+".cases");
 mt19937 r;int orders[24][64];set<tuple<int,int,int>> seen;
 for(int seed=0;seed<24;seed++){
  r.seed(45100+seed);for(int k=0;k<64;k+=4){
   auto a=orders[seed]+k;iota(a,a+4,0);for(int j=3;j>0;j--)swap(a[j],a[r()%(j+1)]);
  }
 }
 for(int ph:{0,1,2})for(int link:{0,1})for(char obs:string("NHPZ"))for(int delay:{1,4,16,0})for(int drift:{-1,1,2,3}){
  bool parity=drift==-1;
  if((obs=='H'&&!delay)||(parity&&(obs!='N'||!delay)))continue;
  Test w{{6,m,kind,law},ph,link,obs};
  string key=to_string(m)+","+law+","+to_string(kind)+","+to_string(ph)+","+to_string(link)+","+obs+","+to_string(delay)+","+to_string(drift);
  Count rows[2][8]{}; Stats st[2]{};long release[2]{},collision[2]{},held[2]{},sat[2]{};
  for(int seed=0;seed<24;seed++){
   G g;int prev=0;bool learned[8]{};
   for(int t=0;t<64;t++){
    int half=t/32,j=orders[seed][t],s=3+j/2,a=1+j%2,v=w.show(s,prev);
    int target=parity?(half?6:9):(half?1<<drift:8);
    int want=parity?target:target==8?9:6;
    int p[8]{},solo=w.probe(g,prev,p,parity&&!kind);
    for(int k=0;k<(parity&&!kind?8:6);k++){
     auto&z=rows[half][k];if(!(t%32))z.streak=0;
     z.n++;z.truth+=p[k]==target;z.reverse+=p[k]==(parity?(15^target):8);
     z.policy+=p[k]==want;z.opposite+=p[k]==(15^want);
     z.hit+=pc(p[k]&target);z.falsePos+=pc(p[k]&~target);
     if(p[k]==want){
      z.streak++;
      if(z.streak==4){z.stable++;z.first+=t%32-2;if(half)z.both+=learned[k];else learned[k]=true;}
      if(t%32==31)z.ends++;
      if(k==4)z.unique+=!!(solo&p[k]);
      if(k==6)z.changed+=p[6]!=p[7];
      if(parity&&(k==4||k==6)&&seen.emplace(k,half,k==4?bool(solo&p[k]):p[6]!=p[7]).second){
       examples<<key<<','<<seed<<','<<t<<','<<names[k]<<','<<p[k]<<','<<solo<<','<<p[7]<<',';
       for(int u=0;u<t;u++)examples<<orders[seed][u];examples<<'\n';
      }
     }else z.streak=0;
    }
    auto step=[&](const Rows&i){
     B old=used(g,48)&inner;w.q.tick(g,i,&st[half]);release[half]+=pc(old&~used(g,48));
    };
    if(ph!=1)step(pulses(!ph&&v?bit(v):0));
    step(w.action(v,a));
    step(pulses((target&bit(j))?Y:0));
    int f=0;for(int l=0;l<6;l++)f+=pc(g.g[l]&63);sat[half]+=f==30;
    B active=used(g,48)&inner;
    EACH(b,active){
      held[half]+=!!(g.longer[b]&Y);
      collision[half]+=pc((g.g[1]&bit(b))|(g.g[2]&bit(b)))&&((g.g[1]&g.g[2]&bit(b))||(g.g[3]&g.g[4]&bit(b)));
    }
    for(int u=0;u<delay;u++)step(pulses(obs=='H'?bit(s):0));
    prev=s;
   }
  }
  for(int h=0;h<2;h++){
   if(!h&&!parity&&drift!=3)continue;
   auto &o=st[h];meta<<key<<','<<h<<','<<o.born<<','<<o.reuse<<','<<o.busy<<','<<o.multi<<','<<o.up<<','<<o.down<<','<<o.peak<<','<<release[h]<<','<<collision[h]<<','<<held[h]<<','<<sat[h]<<'\n';
   for(int k=0;k<(parity&&!kind?8:6);k++){
    auto&z=rows[h][k];out<<key<<','<<h<<','<<names[k]<<','<<z.n<<','<<z.truth<<','<<z.reverse<<','<<z.policy<<','<<z.opposite<<','<<z.unique<<','<<z.changed<<','<<z.stable<<','<<z.both<<','<<z.ends<<','<<z.hit<<','<<z.falsePos<<'\n';
   }
  }
 }
}
