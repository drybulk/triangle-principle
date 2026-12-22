#include <bits/stdc++.h>
using namespace std;
using V=vector<int>;
int N,M,K,mode,id,T;
int tag(int u){return u|(u<<5)|(u<<9)|(u<<13);}
int cls(int x){return !x?0:((x&15)!=0)+2*bool(x&16);}
int contact(int x,int y){return bool(x&y)+2*bool((x|y)&((x|y)-1));}
int joinPath(int x,int y){
 int mixed=((x|y)&16)||(((x|y)&15)&(((x|y)&15)-1));
 return (x&y&15)|(mixed<<4)|(x&(15<<5))|(y&(15<<9));
}
struct Counts{
 long long w[4]{},pivot[4]{},direct[4]{},born[4]{},stock[4]{},active[4]{},use=0,birth=0;
};
struct State{
 V g,f,p;vector<V> hist;
 State():g(M),f(M),p(M),hist(K,V(M)){}
 void step(const V& obs,Counts* z=nullptr){
    fill(p.begin(),p.end(),0);
    for(int i=0;i<M;i++)if(g[i]&&(mode==2||f[i])){
        int a=i/N,b=i%N,x=f[i]?f[i]:g[i];
        bool used=false;
        for(int j=b*N;j<b*N+N;j++)if(g[j]&&j%N!=a&&(mode==1||bool(f[i])!=bool(f[j]))){
            int y=mode==2&&f[j]?f[j]:g[j];
            int h=joinPath(x,y);
            p[a*N+j%N]|=h;used=true;
            if(z){
                z->w[cls(h)]++;
                z->pivot[contact((x>>9)&15,(y>>5)&15)]++;
                if((x>>13)&&(y>>13))z->direct[contact(x>>13,y>>13)]++;
            }
        }
        if(z)z->use+=used;
    }
    rotate(hist.begin(),hist.begin()+1,hist.end());
    for(int i=0;i<M;i++){
        if(z&&p[i]&&!g[i]&&!obs[i]){z->born[cls(p[i])]++;z->birth++;}
        hist.back()[i]=f[i]=p[i]|obs[i];
        int v=0;for(auto& row:hist)v|=row[i];g[i]=v;
        if(z){z->stock[cls(v)]++;z->active[cls(f[i])]++;}
    }
 }
 string key()const{
    string s;for(auto& h:hist)for(int x:h)s+=char(bool(x));return s;
 }
};
int countV(const V& v){return count_if(v.begin(),v.end(),[](int a){return a!=0;});}
struct Event{V obs;vector<int> y,vert;};
struct Score{
 long long n=0,h=0,base=0,same=0,other=0,first=0,last=0,novel=0;
 void add(int x,int y,int freq,bool fresh){
    n++;base+=freq;
    if(!y)return;
    h++;novel+=fresh;
    if(x&15){same+=bool(x&y&15);other+=!(x&y&15);}
    first+=bool((x>>5)&y);last+=bool((x>>9)&y);
 }
};
string model(){return to_string(id)+","+(mode==1?"G3":"XOR")+","+to_string(K)+",";}
ofstream scores("score.csv"),counts("origin.csv"),crosses("cross.csv"),tail("tail.csv");
const string names[]={"merged","pure","mixed","dual","split","plus","minus","both","copy","plusNew","pureProof"};
struct Snapshot{V y;array<V,2> g,p;};
#include "conditional.h"
#include "voice.h"
int main(){
 ios::sync_with_stdio(false);cin.tie(nullptr);
 scores<<"song,mode,k,set,part,slots,truth,n,h,expected,same,other,first,last,novel\n";scores<<setprecision(15);
 counts<<"song,mode,k,arm,T,cap,cls,W,pivot,direct,born,G,F\n";
 crosses<<"song,mode,k,set,part,pairs,own,swap,win,loss\n";
 tail<<"song,mode,k,arm,from,period,F64,G64,birth64,lateBirth,pure64,mixed64,dual64,cycleBirth\n";
 while(cin>>id>>N>>T){
  M=N*N;vector<Event> song(T);V freq(M),vert(M);int slots=0,truth=0,harm=0;
  for(auto& v:song){
    int z;cin>>z;v.obs.resize(M);slots+=bool(z);truth+=z;
    while(z--){int e,u;cin>>e>>u;v.y.push_back(e);v.obs[e]=tag(u);freq[e]++;}
    cin>>z;harm+=z;while(z--){int e;cin>>e;v.vert.push_back(e);vert[e]++;}
  }
  for(mode=1;mode<=2;mode++)for(K=4;K<=8;K+=4){
    State q;State sep[4];Counts stat,sub;
    Diagnostic diagnostic(song);
    vector<Snapshot> snaps;Score metric[4][11];V ever(M),zero(M);
    auto project=[&](V State::* ptr){
        V z(M);for(auto& a:sep)for(int e=0;e<M;e++)z[e]|=(a.*ptr)[e];return z;
    };
    auto advance=[&](const V& y,Counts* a,Counts* b){
        q.step(y,a);
        for(int j=0;j<4;j++){
            V o(M);for(int e=0;e<M;e++)if(y[e]&(1<<j))o[e]=tag(1<<j);
            sep[j].step(o,b);
        }
    };
    for(auto& v:song){
        diagnostic.add(v,q,sep);
        if(!v.y.empty()){
          V sg=project(&State::g),sf=project(&State::f),sp=project(&State::p);
          snaps.push_back({v.y,{q.g,sg},{q.p,sp}});
          auto record=[&](int k,int e,int x,int u,int y,int f){
            auto add=[&](int j,int a){metric[k][j].add(a,y,f,!ever[e]);};
            if(x){add(0,x);add(cls(x),x);if(u)add(7,x);else{add(5,x);if(!ever[e])add(9,x);}
              if(x&15)add(10,tag(x&15));}
            if(u){add(4,u);if(!x)add(6,u);}
            if(k==0&&x>>13)add(8,tag(x>>13));
            if(mode==1&&k<3)assert((x&15)==(u&15));
          };
          for(int e=0;e<M;e++){
            int y=v.obs[e]&15;
            record(0,e,q.g[e],sg[e],y,freq[e]);record(1,e,q.f[e],sf[e],y,freq[e]);
            record(2,e,q.p[e],sp[e],y,freq[e]);
            if(e/N<e%N){
              int rev=e%N*N+e/N;
              record(3,e,q.g[e]|q.g[rev],sg[e]|sg[rev],find(v.vert.begin(),v.vert.end(),e)!=v.vert.end(),vert[e]);
            }
          }
          for(int e:v.y)ever[e]=1;
        }
        advance(v.obs,&stat,&sub);
    }
    diagnostic.finish(q,sep,slots);
    conditional_score(snaps);
    for(int i=0;i<4;i++)for(int j=0;j<11;j++){
      auto r=metric[i][j];if((i!=0&&j==8)||(i==3&&j>=8))continue;
      scores<<model()<<"GFPH"[i]<<','<<names[j]<<','<<slots<<','<<(i==3?harm:truth)<<','<<r.n<<','<<r.h<<','<<double(r.base)/slots<<','<<(i==3?0:r.same)<<','<<(i==3?0:r.other)<<','<<(i==3?0:r.first)<<','<<(i==3?0:r.last)<<','<<(i==3?0:r.novel)<<'\n';
    }
    for(int i=1;i<=3;i++)for(int a=0;a<=1;a++){
        auto& z=a?sub:stat;
        counts<<model()<<(a?"split":"merged")<<','<<T<<','<<N*(N-1)<<','<<i<<','<<z.w[i]<<','<<z.pivot[i]<<','<<z.direct[i]<<','<<z.born[i]<<','<<z.stock[i]<<','<<z.active[i]<<'\n';
    }
    for(int b=0;b<2;b++)for(int j:{0,1,2,3,4,5,6}){
        int total=0,l=0,r=0,win=0,loss=0;
        for(int i=1;i<slots;i++)for(int u=i+1;u<slots;u++){
            bool share=false;for(int e:snaps[i-1].y)for(int h:snaps[u-1].y)share|=e==h;
            if(!share||snaps[i].y==snaps[u].y)continue;
            auto h=[&](int p,int t){
                auto& x=b?snaps[p].p:snaps[p].g;int val=0;
                for(int e:snaps[t].y){
                    int m=x[0][e],s=x[1][e];
                    val+=j==0?bool(m):j==4?bool(s):j==5?m&&!s:j==6?s&&!m:cls(m)==j;
                }return val;
            };
            int own=h(i,i)+h(u,u),swap=h(i,u)+h(u,i);
            total++;l+=own;r+=swap;win+=own>swap;loss+=own<swap;
        }
        crosses<<model()<<(b?"P":"G")<<','<<names[j]<<','<<total<<','<<l<<','<<r<<','<<win<<','<<loss<<'\n';
    }
    for(int arm=0;arm<2;arm++){
        map<string,pair<int,long long>> seen;
        int from=-1,period=0,ff=0,gg=0,cl[4]={};long long born=0,late=0,cb=-1,b64=0;
        for(int t=0;t<=512;t++){
            if(!period){
                string key=arm?"":q.key();if(arm)for(auto& s:sep)key+=s.key();
                if(seen.count(key)){auto [j,b]=seen[key];from=j;period=t-j;cb=born-b;}
                else seen[key]={t,born};
            }
            if(t==64){
                V g=arm?project(&State::g):q.g;gg=countV(g);ff=countV(arm?project(&State::f):q.f);
                for(int x:g)cl[cls(x)]++;
                b64=born;
            }
            if(t>=64&&period)break;
            if(t==512)break;
            Counts z;
            if(arm)for(auto& s:sep)s.step(zero,&z);else q.step(zero,&z);
            born+=z.birth;if(t>=32&&t<64)late+=z.birth;
        }
        tail<<model()<<(arm?"split":"merged")<<','<<from<<','<<period<<','<<ff<<','<<gg<<','<<b64<<','<<late<<','<<cl[1]<<','<<cl[2]<<','<<cl[3]<<','<<cb<<'\n';
    }
  }
 }
}
