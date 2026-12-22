// Fixed integer delay. Exact arrival sets, with ages for G/F.
#include <bits/stdc++.h>
using namespace std;
constexpr int N=40,M=39,D=96,K=384;
using Mask=uint64_t;
using Row=array<Mask,N>;
Mask bit(int i){return Mask(1)<<i;}
int pop(Mask x){return __builtin_popcountll(x);}
int pos(Mask x){return __builtin_ctzll(x);}
constexpr Mask SOUND=(Mask(1)<<M)-1;
struct Model{
    Row g{},f{};
    array<Row,D> ring{};
    int endG[N][N]{};
    Row step(int t,const Row& obs,bool copy){
        Row due=ring[t%D],writes=obs,used{},prop{};
        if(!copy){
          for(int i=0;i<N;i++)for(Mask bs=(g[i]&~f[i])|due[i];bs;bs&=bs-1){
            int b=pos(bs);
            Mask cs=((due[i]&bit(b))?(g[b]&~f[b]):due[b])&~bit(i);
            if(!cs) continue;
            used[i]|=bit(b);used[b]|=cs;prop[i]|=cs;
          }
          for(int i=0;i<N;i++)writes[i]|=prop[i]&~used[i];
        }
        Row births{};
        for(int i=0;i<N;i++){
            births[i]=writes[i]&~g[i]&~obs[i];
            for(Mask bs=writes[i];bs;bs&=bs-1)endG[i][pos(bs)]=t+K;
            for(Mask bs=g[i];bs;bs&=bs-1){
                int j=pos(bs);
                if(endG[i][j]==t)g[i]&=~bit(j);
                if(endG[i][j]==t+K-D)f[i]&=~bit(j);
            }
            g[i]|=writes[i];f[i]|=writes[i];
        }
        ring[t%D]=writes;
        return births;
    }
};
struct Metric{
    long long ticks=0,pred=0,truth=0,hit=0,extra=0,exhit=0,misscopy=0,misshit=0,
        liftden=0,allpred=0,first=0,firsthit=0,notseen=0,internal=0,delta=0,deltaH=0,minusH=0;
    int counts[M][M]{};
    vector<Row> preds,truths;
    double local() const{
        double total=0;
        for(int a=0;a<ticks;a+=16){
            int b=min(a+16,int(ticks));
            long long h=0;
            for(int j=a;j<b;j++)for(int k=a;k<b;k++)for(int i=0;i<M;i++)
                h+=pop(preds[j][i]&truths[k][i]);
            total+=double(h)/(b-a);
        }
        return total;
    }
    void tally(const Row& a,const Row& obs,const Row& c,const Row& flat,const Row& seen,const Row& births){
        int y=0,q=0;for(int i=0;i<M;i++)y+=pop(obs[i]);
        if(y){preds.push_back(a);truths.push_back(obs);}
        ticks+=y>0;truth+=y;
        for(int i=0;i<M;i++){
            Mask b=a[i]&SOUND;
            allpred+=pop(b);internal+=pop(births[i]&SOUND);
            if(!y)continue;
            Mask o=obs[i],d=c[i],z=flat[i]&SOUND;
            q+=pop(b);hit+=pop(o&b);
            extra+=pop(b&~d);exhit+=pop(o&b&~d);
            misscopy+=pop(d&~b);misshit+=pop(o&d&~b);
            first+=pop(o&~seen[i]);firsthit+=pop(o&b&~seen[i]);
            notseen+=pop(b&~seen[i]);
            delta+=pop(b^z);deltaH+=pop(o&b&~z);minusH+=pop(o&z&~b);
            for(Mask j=b;j;j&=j-1)counts[i][pos(j)]++;
        }
        pred+=q;liftden+=q*y;
    }
};
int main(){
    int length,start,x,y;cin>>length>>start>>x>>y;
    vector<Row> score(length+1),shuffle(length+1);
    int freq[M][M]{};
    for(int k=0;k<2;k++){
        auto& v=k?shuffle:score;
        int n;cin>>n;while(n--){int t,i,j;cin>>t>>i>>j;v[t][i]|=bit(j);if(!k)freq[i][j]++;}
    }
    cout<<"history,model,read,ticks,truth,pred,hit,extra,exhit,misscopy,misshit,uniform_expected,perm_expected,allpred,first,firsthit,notseen,internal,vsflat_xor,vsflat_gain,vsflat_loss,block16_expected\n";
    for(int rep=0;rep<2;rep++){
        Model s[4]{};
        for(int pass=0;pass<2;pass++){
            Metric metr[4][3]{};
            Row seen{};
            for(int k=1;k<=length;k++){
                int t=k+pass*length;
                const Row& obs=rep&&!pass?shuffle[k]:score[k];
                Row pre[4][3];
                for(int m=0;m<4;m++){pre[m][0]=s[m].g;pre[m][1]=s[m].f;pre[m][2]=s[m].ring[t%D];}
                for(int m=0;m<4;m++){
                    Row ext=obs;
                    if(!pass&&k==start&&m>=2){
                        int j=m==2?x:y;
                        ext[M]|=bit(j);ext[j]|=bit(M);
                    }
                    auto births=s[m].step(t,ext,m==0);
                    if(!rep||pass) for(int z=0;z<3;z++)
                        metr[m][z].tally(pre[m][z],obs,pre[0][z],pre[1][z],seen,births);
                }
                for(int i=0;i<M;i++)seen[i]|=obs[i];
            }
            if(rep&&!pass)continue;
            for(int m=0;m<4;m++)for(int z=0;z<3;z++){
                auto& a=metr[m][z];
                long long expected=0;
                for(int i=0;i<M;i++)for(int j=0;j<M;j++)expected+=freq[i][j]*a.counts[i][j];
                cout<<setprecision(12)<<(rep?"shuffle":pass?"repeat":"cold")<<','<<array<string,4>{"copy","flat","m49","m77"}[m]<<','<<"GFD"[z]<<','
                <<a.ticks<<','<<a.truth<<','<<a.pred<<','<<a.hit<<','<<a.extra<<','<<a.exhit<<','<<a.misscopy<<','<<a.misshit<<','<<double(a.liftden)/(M*(M-1))<<','<<double(expected)/a.ticks<<','<<a.allpred<<','<<a.first<<','<<a.firsthit<<','<<a.notseen<<','<<a.internal<<','<<a.delta<<','<<a.deltaH<<','<<a.minusH<<','<<a.local()<<'\n';
            }
        }
    }
}
