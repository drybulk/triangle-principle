#include <bits/stdc++.h>
using namespace std;
using B=uint64_t;
using R=array<B,64>;
int pc(B x){return __builtin_popcountll(x);}
B bit(int i){return B(1)<<i;}
int lo(B b){return __builtin_ctzll(b);}
struct State{
 R g{},f{},past[8]{},seen{},fresh{};
 int pos=0;
 void step(const R& obs,int mode){
    R prop{},used{};
    if(mode)for(int a=0;a<64;a++)for(B m=mode==1?f[a]:g[a];m;m&=m-1){
        int b=lo(m);
        B z=(mode==1?g[b]:(f[a]&bit(b))?g[b]^f[b]:f[b])&~bit(a);
        if(!z)continue;
        prop[a]|=z;used[a]|=bit(b);used[b]|=z;
    }
    for(int a=0;a<64;a++){
        B p=mode==3?prop[a]&~used[a]:prop[a];
        fresh[a]=p&~(g[a]|obs[a]);
        past[pos][a]=f[a]=p|obs[a];seen[a]|=obs[a];
        B s=0;for(auto& row:past)s|=row[a];
        g[a]=s;
    }
    pos=(pos+1)%8;
 }
};
struct Song{
 vector<R> v;
 int first;
 vector<int> anchor;
};
struct Stats{
 long long y=0,n=0,h=0,empty=0,nov=0,newHit=0,early=0,eh=0,en=0,late=0,lh=0,ln=0;
 double expected=0;
};
using Seq=vector<R>;
int main(){
 ios::sync_with_stdio(false);
 Song songs[60];
 for(auto& s:songs){
    int l;cin>>l;s.v.resize(l);s.first=-1;
    for(int t=0;t<l;t++){
        int n;cin>>n;B u=0;
        while(n--){int a,b;cin>>a>>b;s.v[t][a]|=bit(b);u|=bit(a)|bit(b);}
        if(s.first<0&&u){s.first=t;while(u){s.anchor.push_back(lo(u));u&=u-1;}}
    }
 }
 ofstream out("raw.csv");
 out<<"song,mode,m,arm,rep,read,y,n,h,empty,nov,newHit,expected,early,eh,en,late,lh,ln,births,lateBirths\n";
 out<<setprecision(13);
 for(int i=0;i<60;i++){
    auto& s=songs[i];
    int freq[64][64]={};int slots=0;
    for(auto& o:s.v){
        bool any=false;
        for(int a=1;a<64;a++)for(B b=o[a];b;b&=b-1){freq[a][lo(b)]++;any=true;}
        slots+=any;
    }
    auto shuffleSeq=[&](int seed,bool tail){
        Seq v=s.v;vector<int> idx;
        for(int j=s.first+1;j<int(v.size())-(tail?8:0);j++)if(v[j]!=R{})idx.push_back(j);
        mt19937 gen(340000+10*i+seed);
        for(int j=int(idx.size())-1;j>0;j--)swap(v[idx[j]],v[idx[gen()%(j+1)]]);
        return v;
    };
    for(int mode=0;mode<4;mode++)for(int pool=0;pool<=(mode!=0);pool++){
        auto run=[&](const Seq& pre,const Seq& test,const Song& head,string arm,int rep){
            Stats res[6];long long births=0,lateBirths=0;
            vector<int> seeds=pool?head.anchor:vector<int>{0};
            for(int anchor:seeds){
                State e,copy;
                auto advance=[&](R o,bool start){
                    copy.step(o,0);
                    if(start&&anchor){o[0]|=bit(anchor);o[anchor]|=1;}
                    e.step(o,mode);
                };
                for(int t=0;t<int(pre.size());t++)advance(pre[t],t==head.first);
                for(int t=0;t<int(test.size());t++){
                    const R& o=test[t];bool event=o!=R{};
                    for(int a=1;a<64;a++){
                        B g=e.g[a]&~B(1),f=e.f[a]&~B(1),c=copy.g[a];
                        assert((g&c)==c);
                        B sets[]={g,f,g&~c,e.fresh[a]&~B(1),copy.seen[a],g&~copy.seen[a]};
                        for(int j=0;j<(mode==0?5:6);j++){
                            if((mode==0&&(j==2||j==3))||(mode&&j==4))continue;
                            auto& r=res[j];B p=sets[j];
                            if(!event){r.empty+=pc(p);continue;}
                            int h=pc(p&o[a]),n=pc(p),y=pc(o[a]);
                            r.h+=h;r.n+=n;r.y+=y;
                            r.nov+=pc(o[a]&~copy.seen[a]);r.newHit+=pc(o[a]&p&~copy.seen[a]);
                            if(t<8){r.early+=y;r.eh+=h;r.en+=n;}
                            else{r.late+=y;r.lh+=h;r.ln+=n;}
                            for(B q=p;q;q&=q-1)r.expected+=freq[a][lo(q)];
                        }
                    }
                    advance(o,pre.empty()&&t==s.first);
                    for(int a=1;a<64;a++){
                        int k=pc(e.fresh[a]&~B(1));births+=k;if(t>=8)lateBirths+=k;
                    }
                }
            }
            const char* readout[]={"G","F","extra","birth","ever","unseen"};
            for(int j=0;j<6;j++){
                auto r=res[j];if(!r.y)continue;
                out<<i+1<<','<<mode<<','<<pool<<','<<arm<<','<<rep<<','<<readout[j];
                for(double x:vector<double>{double(r.y),double(r.n),double(r.h),double(r.empty),double(r.nov),double(r.newHit),r.expected/slots,double(r.early),double(r.eh),double(r.en),double(r.late),double(r.lh),double(r.ln),double(births),double(lateBirths)})out<<','<<x/seeds.size();
                out<<'\n';
            }
        };
        auto& prev=songs[(i+59)%60];
        run({},s.v,s,"cold",0);
        run(s.v,s.v,s,"same",0);
        run(prev.v,s.v,prev,"other",0);
        for(int j=0;j<5;j++){
            Seq v=shuffleSeq(j,false);
            run(v,s.v,s,"mixed",j);
            run(shuffleSeq(j,true),s.v,s,"tail",j);
            run({},v,s,"coldMix",j);
            run(s.v,v,s,"sameMix",j);
        }
    }
    out.flush();

 }
 return 0;
}
