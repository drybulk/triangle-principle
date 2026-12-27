#define RAW_LIB
#include "raw.cpp"
int main(){
    ofstream o("counter.csv"),l("witness.csv"),k("pairs.csv");
    o<<"lag,noise,t,motorChanged,bgChanged,motorBits,bgBits,sameG,actionOnly,bgOnly,both,neither\n";
    l<<"noise,t,source,via,dest,firstF,secondF,firstBirth\n";
    k<<"arm,lag,noise,interval,laps,wait,pairs,Wboth,preBoth,soleBoth,Pboth,addedBoth,rows,via,preVia,liveHit,offHit,background,onlyCausal,reverseOnly\n";
    for(int lag=0;lag<=2;lag++)for(string noise:{"none","locked","early"}){
        Tape z[4];Trace a[4];
        for(int i=0;i<4;i++){z[i].resize(17);scene(z[i],0,i/2,i%2,lag,noise);}
        for(int t=0;t<=16;t++){
            int ax=0,bx=0,an=0,bn=0,eq=0,cat[4]={};
            for(int i=0;i<4;i++){
                B diff=(z[i][t]^z[i^2][t])&S,other=(z[i][t]^z[i^1][t])&S;
                ax+=!!diff;bx+=!!other;an+=countB(diff);bn+=countB(other);
                auto& g=a[i].g;
                if(!i&&lag==1&&t<=6){
                    for(int u=0;u<n;u++)EACH(v,g.g[u])EACH(c,g.g[v]&~bit(u)){
                        bool f=g.f[u]&bit(v),h=g.f[v]&bit(c);
                        if(f!=h)l<<noise<<','<<t<<','<<u<<','<<v<<','<<c<<','<<f<<','<<h<<','<<!(g.g[u]&bit(c))<<'\n';
                    }
                }
                a[i].tick(edges(t?z[i][t-1]:0,z[i][t],false),"pin");
            }
            for(int i=0;i<4;i++){
                int u=1+i/2;
                B d=a[i].g.g[u]&S;
                eq+=!!(d&bit(3+i/2))==!!(d&bit(5+i%2));
                EACH(c,d){
                    bool depends=!(a[i^2].g.g[u]&bit(c)),external=!(a[i^1].g.g[u]&bit(c));
                    cat[depends+2*external]++;
                }
            }
            o<<lag<<','<<noise<<','<<t<<','<<ax<<','<<bx<<','<<an<<','<<bn<<','<<eq<<','<<cat[1]<<','<<cat[2]<<','<<cat[3]<<','<<cat[0]<<'\n';
        }
        for(string arm:policies)for(int gap:{5,9,17})for(int laps:{1,4}){
            array<int,4> order={0,1,2,3};
            map<int,array<int,12>> data;
            do{
                Tape t((4*laps-1)*gap+lag+2);
                for(int j=0;j<4*laps;j++)scene(t,j*gap,order[j%4]/2,order[j%4]%2,lag,noise);
                Trace r;B prev=0;
                for(auto b:t){r.tick(edges(prev,b,false),arm);prev=b;}
                int at=0;
                for(int wait:{16,128}){
                    while(at<wait)r.tick({},arm),at++;
                    auto &v=data[wait];Trial h[]={probe(r.g,arm,1),probe(r.g,arm,2)};
                    bool all[5]={true,true,true,true,true};
                    for(int j:{0,1}){
                        auto b=h[j];B target=bit(3+j);
                        int index=0;
                        for(auto m:{b.via,b.via&b.stored,b.unique,b.output,b.induced})all[index++]&=m==target;
                        v[5]+=countB(b.via);v[6]+=countB(b.via&b.stored);
                        v[7]+=!!(b.output&target);v[8]+=!!(h[1-j].output&target);
                        v[9]+=countB(b.output&(bit(5)|bit(6)));
                        v[10]+=b.output==target;v[11]+=b.output==bit(4-j);
                    }
                    for(int e=0;e<5;e++)v[e]+=all[e];
                }
            }while(next_permutation(order.begin(),order.end()));
            for(auto &[d,v]:data){
                k<<arm<<','<<lag<<','<<noise<<','<<gap<<','<<laps<<','<<d<<",24";
                int i=0;
                for(int h:v){if(i++==5)k<<",48";k<<','<<h;}
                k<<'\n';
            }
        }
    }
}
