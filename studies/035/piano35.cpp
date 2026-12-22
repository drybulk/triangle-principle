#define main run34
#include "../034/piano34.cpp"
#undef main
using Tri=array<Row,N>;
struct Window{
    Tri w{};
    Row c{},u{};
    void add(int a,int b,Mask z){
        w[a][b]|=z;c[a]|=z;u[a]|=bit(b);u[b]|=z;
    }
};
int hit(const Row& l,const Row& r){int n=0;for(int a=0;a<M;a++)n+=pop(l[a]&r[a]);return n;}
int total(const Row& a){return hit(a,a);}
double dist(int a,int b,int h){return a+b?1.-double(h)/(a+b-h):0;}
double distanceW(const Window& a,const Window& b){
    int i=0,n=0,m=0;
    for(int k=0;k<M;k++){i+=hit(a.w[k],b.w[k]);n+=total(a.w[k]);m+=total(b.w[k]);}
    return dist(n,m,i);
}
struct Scene{
    Row target,prev,g,copy,rev{},pending;
    Window one,win; Row obs{};
    int t;
};
const vector<string> names={"G","copy","rev","pending","C1","U1","C96","U96","Q1"};
Row writes(const Window&,const Row&);
vector<Row> readout(const Scene& a){return {a.g,a.copy,a.rev,a.pending,a.one.c,a.one.u,a.win.c,a.win.u,writes(a.one,a.obs)};}
struct Table{
    int n=0,own=0,cross=0,w=0,l=0;double d1=0,d96=0,dg=0,dr=0;
};
Row writes(const Window& w,const Row& obs){
    Row q{};for(int a=0;a<M;a++)q[a]=w.c[a]&~w.u[a]&~obs[a];
    return q;
}
int diff(const Row& x,const Row& y,const Scene& a,const Scene& b){
    return hit(x,a.target)+hit(y,b.target)-hit(x,b.target)-hit(y,a.target);
}
void intervene(ofstream& f,int pass,const Scene& a,const Scene& b,int off,int* midi){
    int base=diff(a.one.c,b.one.c,a,b);
    if(base<=0)return;
    int after=diff(writes(a.one,a.obs),writes(b.one,b.obs),a,b);
    int n=0;
    for(int k=0;k<2;k++){
        const Scene& x=k?b:a;const Scene& y=k?a:b;
        auto yw=writes(y.one,y.obs);
        for(int i=0;i<M;i++)for(int j=0;j<M;j++)
        for(Mask z=x.one.w[i][j]&x.target[i]&~y.target[i];z;z&=z-1){
            n++;
            int c=pos(z);
            Window cut=x.one;cut.w[i][j]&=~bit(c);
            Row cc=x.one.c;cc[i]&=~bit(c);
            for(int l=0;l<M;l++)cc[i]|=cut.w[i][l]&bit(c);
            int d=diff(cc,y.one.c,x,y);

            if(a.g!=b.g&&a.copy!=b.copy)continue;
            for(int mode=0;mode<3;mode++){
                Window r{};
                for(int u=0;u<M;u++)for(int v=0;v<M;v++){
                    Mask m=x.one.w[u][v];
                    if(!mode&&u==i&&v==j)m&=~bit(c);
                    if(mode){
                        int src=mode==1?i:j,dst=mode==1?j:c;
                        if(u==src&&v==dst)m=0;
                        if(v==src)m&=~bit(dst);
                    }
                    if(m)r.add(u,v,m);
                }
                if(!mode)assert(d==diff(r.c,y.one.c,x,y));
                f<<pass<<','<<x.t+off<<','<<y.t+off<<','<<(x.g==y.g)<<','<<(x.copy==y.copy)<<','<<midi[i]<<','<<midi[j]<<','<<midi[c]<<','<<mode<<','<<base<<','<<diff(r.c,y.one.c,x,y)<<','<<after<<','<<diff(writes(r,x.obs),yw,x,y)<<'\n';
            }
        }
    }
    assert(n);

}
int main(){
    int L,off,Kobs;cin>>L>>off>>Kobs;vector<Row> input(L+1);vector<int> times(Kobs);
    for(auto &t:times){int n;cin>>t>>n;while(n--){int a,b;cin>>a>>b;input[t][a]|=bit(b);}}
    int np;cin>>np;vector<pair<int,int>> pairs(np);for(auto&[i,j]:pairs)cin>>i>>j;
    int midi[M];for(auto&v:midi)cin>>v;
    ofstream out("piano35.csv");
    out<<"pass,group,type,read,n,own,cross,win,tie,loss,W1_distance,W96_distance,G_distance,read_distance\n";
    ofstream cuts("piano35_cuts.csv");
    cuts<<"pass,t,other,Gsame,Copysame,a,b,c,cut,Cbefore,Cafter,Qbefore,Qafter\n";
    Model engine,copy;vector<Window> ring(D);
    for(int pass=1;pass<=3;pass++){
        vector<Scene> v;v.reserve(Kobs);
        long long pred=0,hits=0;
        for(int k=1;k<=L;k++){
            int t=k+(pass-1)*L;
            if(total(input[k])){
                Scene a{};a.g=engine.g;a.pending=engine.f;a.copy=copy.g;a.target=input[k];a.t=k;
                if(v.size())a.prev=v.back().target;
                a.one=ring[(t-1)%D];a.obs=input[k-1];
                for(int i=0;i<M;i++)for(Mask b=a.copy[i];b;b&=b-1)a.rev[pos(b)]|=bit(i);
                for(auto& w:ring)for(int i=0;i<M;i++){
                    a.win.u[i]|=w.u[i];a.win.c[i]|=w.c[i];
                    for(int b=0;b<M;b++)a.win.w[i][b]|=w.w[i][b];
                }
                v.push_back(a);pred+=total(a.g);hits+=hit(a.g,a.target);
            }
            Window& w=ring[t%D];w={};
            auto& due=engine.ring[t%D];
            for(int i=0;i<M;i++)for(Mask bs=(engine.g[i]&~engine.f[i])|due[i];bs;bs&=bs-1){
                int b=pos(bs);Mask z=(due[i]&bit(b)?engine.g[b]&~engine.f[b]:due[b])&~bit(i);
                if(z)w.add(i,b,z);
            }
            engine.step(t,input[k],false);copy.step(t,input[k],true);
        }
        cerr<<pass<<" G "<<pred<<" hits "<<hits<<" pairs "<<np<<endl;
        assert(pass!=1||(pred==618436&&hits==743));
        assert(pass!=2||(pred==1184158&&hits==818));
        map<tuple<string,string,string>,Table> tables;
        for(auto[i,j]:pairs){
            auto& a=v[i];auto& b=v[j];assert(hit(a.prev,b.prev));
            intervene(cuts,pass,a,b,off,midi);auto x=readout(a),y=readout(b);
            string kind=a.target==b.target?"same":"diff";
            double dg=dist(total(a.g),total(b.g),hit(a.g,b.g)),d1=distanceW(a.one,b.one),d96=distanceW(a.win,b.win);
            vector<string> gs={"all"};
            if(a.prev==b.prev)gs.push_back("exactPrev");
            if(a.g==b.g)gs.push_back("sameG");
            if(dg<=0.0500000001)gs.push_back("nearG");
            if(a.copy==b.copy)gs.push_back("sameCopy");
            if(a.copy==b.copy&&a.g==b.g)gs.push_back("both");
            if(a.t-times[i-1]==b.t-times[j-1])gs.push_back("sameGap");
            if(a.t>K&&b.t>K){
                int k=1;while(k<=K&&input[a.t-k]==input[b.t-k])k++;
                if(k>K)gs.push_back("same384");
            }
            for(int z=0;z<int(x.size());z++){
                int own=hit(x[z],a.target)+hit(y[z],b.target);
                int cross=hit(x[z],b.target)+hit(y[z],a.target);
                for(auto g:gs){
                    auto& q=tables[{g,kind,names[z]}];
                    q.n++;q.own+=own;q.cross+=cross;q.w+=own>cross;q.l+=own<cross;
                    q.d1+=d1;q.d96+=d96;q.dg+=dg;q.dr+=dist(total(x[z]),total(y[z]),hit(x[z],y[z]));
                }
            }
        }
        for(auto&[key,q]:tables){
            auto[g,k,r]=key;
            out<<pass<<','<<g<<','<<k<<','<<r<<','<<q.n<<','<<q.own<<','<<q.cross<<','<<q.w<<','<<q.n-q.w-q.l<<','<<q.l<<setprecision(10)<<','<<q.d1/q.n<<','<<q.d96/q.n<<','<<q.dg/q.n<<','<<q.dr/q.n<<'\n';
        }
        out.flush();
    }
}
