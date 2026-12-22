struct Diagnostic{
 long long sg=0,sf=0,mg=0,mf=0,maxG=0,maxS=0;
 vector<array<int,16>> truth;
 struct C{long long n=0,hit=0,same=0,other=0,exp=0,expectedSame=0;};
 C totals[4];
 Diagnostic(const vector<Event>& song):truth(M){
   for(auto& v:song)for(int e:v.y)truth[e][v.obs[e]&15]++;
 }
 void add(const Event& v,const State& q,State* sep){
   int s=0,m=0;
   for(int e=0;e<M;e++){
     int g=0,f=0;
     for(int j=0;j<4;j++){g|=sep[j].g[e];f|=sep[j].f[e];}
     m+=bool(q.g[e]);s+=bool(g);
     mf+=bool(q.f[e]);sf+=bool(f);
     if(v.y.empty())continue;
     for(int j=0;j<4;j++){
        int labels=(j<2?g:q.g[e])&15;
        if(!labels||(j%2&&q.g[e]>>13))continue;
        C& c=totals[j];c.n++;
        if(int a=v.obs[e]&15){c.hit++;if(a&labels)c.same++;else c.other++;}
        for(int u=1;u<16;u++){
            c.exp+=truth[e][u];if(u&labels)c.expectedSame+=truth[e][u];
        }
     }
   }
   // Exclude initial empty state, add final separately in finish.
   mg+=m;sg+=s;maxG=max<long long>(maxG,m);maxS=max<long long>(maxS,s);
 }
 void finish(const State& q,State* sep,int slots){
    static ofstream o("voice.csv");static bool init=false;
    if(!init){o<<"song,mode,k,type,cap,mg,sg,mf,sf,maxG,maxS,n,hit,same,other,exp,expSame\n";o<<setprecision(14);init=true;}
    add(Event{},q,sep);
    for(int j=0;j<4;j++){
        auto& c=totals[j];
        o<<model()<<j<<','<<N*(N-1)*T<<','<<mg<<','<<sg<<','<<mf<<','<<sf<<','<<maxG<<','<<maxS<<','<<c.n<<','<<c.hit<<','<<c.same<<','<<c.other<<','<<double(c.exp)/slots<<','<<double(c.expectedSame)/slots<<'\n';
    }
 }
};
