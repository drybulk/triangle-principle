#define RAW_LIB
#include "../048/raw.cpp"
#include "policy.hpp"
using Order=array<int,4>;
struct Case{
    string noise;int lag,gap,laps;Order order;
    Tape tape()const{
        Tape t((4*laps-1)*gap+lag+2);
        for(int j=0;j<4*laps;j++){
            int value=order[j%4];
            scene(t,j*gap,value/2,noise=="common"?0:value%2,lag,noise=="common"?"locked":noise);
        }
        return t;
    }
    string id()const{
        string code="s";for(int i:order)code+=to_string(i);
        return noise+","+to_string(lag)+","+to_string(gap)+","+to_string(laps)+","+code;
    }
};
bool same(const Graph&a,const Graph&b){
    return a.g==b.g&&a.f==b.f&&a.derived==b.derived&&a.longer==b.longer&&!memcmp(a.life,b.life,sizeof a.life);
}
struct Roles{R first{},second{};};
Roles enumerate(const Graph&g,const R&i,bool sole){
    Roles r;
    for(int a=0;a<n;a++)EACH(c,i[a]){
        B paths=0;
        for(int b=0;b<n;b++)if((g.g[a]&bit(b))&&(g.g[b]&bit(c))&&
            bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(c)))paths|=bit(b);
        if(sole&&countB(paths)!=1)continue;
        EACH(b,paths){r.first[a]|=bit(b);r.second[b]|=bit(c);}
    }
    return r;
}
struct Run{
    Graph g;int gains=0,extra=0,expire=0,cuts=0;
    int roles[3][3]{};
    void tick(R i,string arm,string cut="none",int at=-1,int skip=-1){
        bool candidate=arm=="hit"||arm=="sole";
        for(int u:{1,2})assert(!(i[u]&S));
        auto old=g.longer;
        if(!candidate)step49(g,n,i,arm);
        else{
            R m=eligible49(g,n,i,arm=="sole");
            auto r=enumerate(g,i,arm=="sole");
            for(int a=0;a<n;a++){
                assert(m[a]==((r.first[a]|r.second[a])&g.derived[a]&~i[a]));
                EACH(c,m[a]){
                    bool first=r.first[a]&bit(c),second=r.second[a]&bit(c);
                    bool target=(a==1||a==2)&&(bit(c)&S);
                    if(cut=="all"||(target&&(cut=="both"||(cut=="end"&&!second)||(cut=="sense"&&!first)))||
                       (cut=="single"&&at*64+a*8+c==skip)){
                        m[a]&=~bit(c);cuts++;continue;
                    }
                    extra++;expire+=g.life[a][c]==1;
                    if(target)roles[first&&second?2:first?0:1][c>=5?2:c==a+2?0:1]++;
                }
            }
            Graph ctrl=g;
            if(cut=="none"){
                auto got=step49(g,n,i,arm);
                assert(got==m);
                apply49(ctrl,n,i,m);assert(same(g,ctrl));
            }else{
                apply49(g,n,i,m);
                if(cut=="all"){step47(ctrl,n,i,"pin");assert(same(g,ctrl));}
            }
        }
        for(int a=0;a<n;a++)gains+=countB(g.longer[a]&~old[a]);
    }
};
struct Eval{
    array<array<B,2>,6> set{};
    Eval(const Graph&g,string arm){
        for(int j:{0,1}){
            int u=j+1;
            Graph h=g;step49(h,n,edges(0,bit(u),false),arm);
            auto p=h.infer(law);
            B via=h.g[u]&~h.f[u]&S;
            assert((h.f[0]&bit(u))&&!(via&~p[0]));
            set[0][j]=g.g[u]&S;set[1][j]=via;set[2][j]=p[0]&S;
            set[4][j]=g.longer[u]&S;set[5][j]=via&g.g[u];
        }
        for(int j:{0,1})set[3][j]=set[2][j]&~set[2][1-j];
    }
    int pass(int j)const{return set[j][0]==bit(3)&&set[j][1]==bit(4);}
    void print(ostream&o)const{
        for(auto row:set)for(auto b:row)o<<','<<(b>>3);
    }
};
string key(const Graph&g){
    string s;
    for(int u=0;u<7;u++){
        for(B b:{g.g[u],g.f[u],g.longer[u],g.derived[u]})s+=char(b);
        for(int j=0;j<7;j++)s+=char(g.life[u][j]);
    }
    return s;
}
void tail(Graph g,string arm,ostream&o){
    unordered_map<string,int> seen;
    for(int t=0;t<=200000;t++){
        auto [it,added]=seen.emplace(key(g),t);
        if(!added){
            int period=t-it->second,wp=1;array<int,6> ok{};vector<string> ws;
            for(int k=0;k<period;k++){
                auto v=Eval(g,arm);
                for(int j=0;j<6;j++)ok[j]+=v.pass(j);
                string w;
                for(int a=0;a<7;a++)EACH(b,g.g[a])EACH(c,g.g[b]&~bit(a))
                    if(bool(g.f[a]&bit(b))!=bool(g.f[b]&bit(c))){
                        w+=char(a);w+=char(b);w+=char(c);
                    }
                ws.push_back(w);step49(g,n,{},arm);
            }
            assert(key(g)==it->first);
            for(;wp<period;wp++)if(!(period%wp)){
                bool equal=true;for(int m=0;m<period;m++)if(ws[m]!=ws[m%wp])equal=false;
                if(equal)break;
            }
            o<<','<<it->second<<','<<period<<','<<wp;
            for(int h:ok)o<<','<<h;
            return;
        }
        step49(g,n,{},arm);
    }
    throw runtime_error("unresolved");
}
#ifndef STUDY_LIB
int main(){
    ofstream out("results.csv"),ab("ablate.csv");
    string cols="arm,noise,lag,interval,laps,order";
    out<<cols<<",gains,extra,lastLife,endGood,endOpp,endBg,senseGood,senseOpp,senseBg,bothGood,bothOpp,bothBg";
    for(int d:{16,128})for(string m:{"G","W","P","diff","L","pre"})out<<','<<m<<d<<"u,"<<m<<d<<"v";
    out<<",start,period,Wperiod,Gpair,Wpair,Ppair,diffPair,Lpair,prePair\n";
    ab<<cols<<",cut,cuts,extra,G,W,P,diff,L,pre\n";
    for(string noise:{"none","locked","early","common"})for(int lag:{0,1,2})for(int gap:{5,9,17})for(int laps:{1,4}){
        Order order={0,1,2,3};
        do{
            Case z{noise,lag,gap,laps,order};auto t=z.tape();
            for(string arm:{"world","pin","active","ttl128","hit","sole"}){
                for(string cut:{"none","all","end","sense","both"}){
                    if(cut!="none"&&arm!="hit"&&arm!="sole")continue;
                    Run r;B prev=0;
                    for(B v:t){r.tick(edges(prev,v,false),arm,cut);prev=v;}
                    assert(!prev);
                    Graph g=r.g;
                    if(cut=="none"){
                        out<<arm<<','<<z.id()<<','<<r.gains<<','<<r.extra<<','<<r.expire;
                        for(auto& row:r.roles)for(auto a:row)out<<','<<a;
                    }
                    for(int d=1;d<=128;d++){
                        step49(g,n,{},arm);
                        if(d==16||d==128){
                            Eval e(g,arm);
                            if(cut=="none")e.print(out);
                            if(d==128&&(arm=="hit"||arm=="sole")){
                                ab<<arm<<','<<z.id()<<','<<cut<<','<<r.cuts<<','<<r.extra;
                                for(int j=0;j<6;j++)ab<<','<<e.pass(j);
                                ab<<'\n';
                            }
                        }
                    }
                    if(cut=="none"){tail(r.g,arm,out);out<<'\n';}
                }
            }
        }while(next_permutation(order.begin(),order.end()));
    }
}
#endif
