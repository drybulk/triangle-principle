#define main study_main
#include "engine.cpp"
#undef main
struct Eval{
 long long n=0,h=0,y=0,empty=0;
 double expected=0;
 void add(int p,int hit,int obs,double ex){
    if(obs){n+=p;h+=hit;y+=obs;expected+=ex;}else empty+=p;
 }
};
int main(){
 ofstream out("control.csv");
 out<<"song,part,read,n,h,y,empty,withinReachExpected\n";
 for(int id=1;id<=60;id++){
    int l;cin>>l;
    State s[4];R reach{};map<pair<int,string>,Eval> table;
    for(int t=0;t<l;t++){
        R o{};int y;cin>>y;for(int j=0;j<y;j++){int a,b;cin>>a>>b;o[a]|=bit(b);}
        R reverse{};
        for(int i=1;i<64;i++)for(B q=s[0].g[i];q;q&=q-1)reverse[lo(q)]|=bit(i);
        int n[10]{},h[10]{};
        for(int i=1;i<64;i++){
            B c=s[0].g[i],u=reach[i]&~bit(i);
            B p[]={c,reverse[i],u,u&~c,s[1].g[i],s[2].g[i],s[3].g[i],s[1].g[i]&~c,s[2].g[i]&~c,s[3].g[i]&~c};
            for(int j=0;j<10;j++){
                if(j!=1)assert(!(p[j]&~u));
                n[j]+=pc(p[j]);h[j]+=pc(o[i]&p[j]);
            }
        }
        const char* names[]={"copy","reverse","reach","reachExtra","G3","XOR","protect","G3extra","XORextra","protectExtra"};
        for(int j=0;j<10;j++){
            double ex=(j>=7&&n[3])?double(n[j])*h[3]/n[3]:0;
            table[{min(3,4*t/l),names[j]}].add(n[j],h[j],y,ex);
        }
        for(int j=0;j<4;j++)s[j].step(o,j);
        for(int i=1;i<64;i++)reach[i]|=o[i];
        for(int b=1;b<64;b++)for(int a=1;a<64;a++)if(reach[a]&bit(b))reach[a]|=reach[b];
    }
    for(auto&[k,v]:table)out<<id<<','<<k.first+1<<','<<k.second<<','<<v.n<<','<<v.h<<','<<v.y<<','<<v.empty<<','<<setprecision(14)<<v.expected<<'\n';
 }
}
