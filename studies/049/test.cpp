#define STUDY_LIB
#include "study.cpp"
// Prediction immediately BEFORE the first result, with the same background in both branches.
B natural(Graph h,string arm,int u,int lag,int bg){
    B now=(u?bit(u):0)|bg;
    if(lag)step49(h,n,edges(0,now,false),arm);
    if(lag==2)step49(h,n,edges(now,0,false),arm);
    return h.infer(law)[0]&S;
}
int main(){
    ofstream o("probe.csv"),c("single.csv"),trace("witness.csv");
    string id="arm,noise,lag,interval,laps,order";
    trace<<id<<",skip,tick,src,dst,role,blocked\n";
    o<<id<<",bg,U,V,idle,clean,added,contrast\n";
    c<<id<<",tick,src,dst,life,role,beforeU,beforeV,cutU,cutV,cutL,cutW\n";
    for(string noise:{"none","locked","early","common"})for(int lag:{0,1,2})for(int gap:{5,9,17})for(int laps:{1,4}){
        Order order={0,1,2,3};
        do{
            Case z{noise,lag,gap,laps,order};auto t=z.tape();
            for(string arm:{"world","pin","active","ttl128","hit","sole"}){
                vector<array<int,5>> events;
                auto replay=[&](int skip){
                    Run r;B prev=0;int j=0;
                    for(B v:t){
                        R i=edges(prev,v,false);
                        if((arm=="hit"||arm=="sole")){
                            auto m=eligible49(r.g,n,i,arm=="sole");
                            auto roles=enumerate(r.g,i,arm=="sole");
                            for(int u:{1,2})EACH(x,m[u]&S){
                                int role=int(bool(roles.first[u]&bit(x)))+2*int(bool(roles.second[u]&bit(x)));
                                if(skip<0)events.push_back({j,u,int(x),r.g.life[u][x],role});
                                if(z.id()=="none,0,5,1,s0123"||z.id()=="early,1,9,1,s0231")
                                    trace<<arm<<','<<z.id()<<','<<skip<<','<<j<<','<<u<<','<<x<<','<<role<<','<<(skip==j*64+u*8+int(x))<<'\n';
                            }
                        }
                        r.tick(i,arm,skip<0?"none":"single",j++,skip);prev=v;
                    }
                    if(skip>=0)assert(r.cuts==1);
                    for(int k=0;k<128;k++)step49(r.g,n,{},arm);
                    return r.g;
                };
                Graph h=replay(-1);
                Eval orig(h,arm);
                for(B bg:noise=="early"&&lag?vector<B>{bit(5),bit(6)}:vector<B>{0}){
                    B u=natural(h,arm,1,lag,bg),v=natural(h,arm,2,lag,bg),b=natural(h,arm,0,lag,bg);
                    auto ok=[](B a,B b){return a==bit(3)&&b==bit(4);};
                    o<<arm<<','<<z.id()<<','<<bg<<','<<(u>>3)<<','<<(v>>3)<<','<<(b>>3)<<','<<ok(u,v)<<','<<ok(u&~b,v&~b)<<','<<ok(u&~v,v&~u)<<'\n';
                }
                if(orig.pass(2)||orig.pass(3))for(auto [j,u,x,life,role]:events){
                    Eval alt(replay(j*64+u*8+x),arm);
                    c<<arm<<','<<z.id()<<','<<j<<','<<u<<','<<x<<','<<life<<','<<role;
                    for(auto &e:{orig,alt})for(B mask:e.set[2])c<<','<<(mask>>3);
                    c<<','<<alt.pass(4)<<','<<alt.pass(1)<<'\n';
                }
            }
        }while(next_permutation(order.begin(),order.end()));
    }
}
