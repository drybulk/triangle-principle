void conditional_score(const vector<Snapshot>& s){
 static ofstream file("conditional.csv");
 static bool init=false;
 if(!init){file<<"song,mode,k,set,from,to,n,h,absent,absHit,expected,ownBoth,swapBoth,ownOne,swapOne\n";init=true;}
 file<<setprecision(14);
 int Nslots=s.size();
 for(int f=0;f<2;f++)for(int block=0;block<=4;block++){
    int lo=block?(block-1)*Nslots/4:0,hi=block?block*Nslots/4:Nslots;
    V avail(M),freq(M),cand(M);
    long long hits=0,tot=0,all=0,ah=0;double exp=0;
    auto snap=[&](int t)->const array<V,2>&{return f?s[t].p:s[t].g;};
    for(int t=lo;t<hi;t++){
        for(int e=0;e<M;e++)if(!snap(t)[1][e]){
            avail[e]++;all++;if(snap(t)[0][e]){cand[e]++;tot++;}
        }
        for(int e:s[t].y)if(!snap(t)[1][e]){
            freq[e]++;ah++;if(snap(t)[0][e])hits++;
        }
    }
    for(int e=0;e<M;e++)if(avail[e])exp+=double(cand[e])*freq[e]/avail[e];
    long long a=0,b=0,c=0,d=0;
    if(block==0)for(int i=1;i<Nslots;i++)for(int u=i+1;u<Nslots;u++){
        bool share=false;for(int e:s[i-1].y)for(int h:s[u-1].y)share|=e==h;
        if(!share||s[i].y==s[u].y)continue;
        for(auto t:{i,u})for(int e:s[t].y){
            int other=t==i?u:i;
            if(!snap(t)[1][e]&&!snap(other)[1][e]){
                a+=bool(snap(t)[0][e]);b+=bool(snap(other)[0][e]);
            }else{
                c+=!snap(t)[1][e]&&snap(t)[0][e];d+=!snap(other)[1][e]&&snap(other)[0][e];
            }
        }
    }
    file<<model()<<"GP"[f]<<','<<lo<<','<<hi<<','<<tot<<','<<hits<<','<<all<<','<<ah<<','<<exp<<','<<a<<','<<b<<','<<c<<','<<d<<'\n';
 }
}
