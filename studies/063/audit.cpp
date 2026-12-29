#include "../061/audit.hpp"
bool same(const Graph&g,const Graph&h){return !memcmp(&g,&h,sizeof g);}
bool miss(const Graph&g,B x){return has(g)&&(changes(project52(g),39,pulse(x),true,false).demote[4]&32);}
void groups(int m,int boundary,const vector<Graph>&graphs,const vector<Obs>&xs,const vector<Graph>&pre,const vector<int>&labels,ofstream&f){
 for(int level=0;level<=3;level++)for(int tied:{0,1}){
    map<string,array<int,3>> count;map<string,int> last;int distinct=0,readBoth=0;
    for(int t=0;t<int(labels.size());t++)if(labels[t]>=0){
        auto &g=graphs[t];string key;
        if(level==0){for(int a=1;a<=4;a++)for(auto row:{&Graph::g,&Graph::f,&Graph::derived,&Graph::longer})key+=char((g.*row)[a]&96);}
        else if(level==1){key.append((char*)&g.g,sizeof(R));key.append((char*)&g.f,sizeof(R));}
        else key.append((char*)&g,level==2?sizeof(R)*4:sizeof(Graph));
        key+=char(xs[t].a);key.append((char*)&xs[t+1].x,sizeof(B));
        if(tied)key+=char(xs[t].tie0);
        if(last.count(key)&&!same(pre[t],pre[last[key]]))distinct++;
        last[key]=t;count[key][labels[t]]++;
    }
    long long total=0,r=0,p=0,op=0,n=0;
    for(auto &[k,c]:count){
        long long a=c[0],b=c[1],d=c[2],z=a+b+d;
        n+=z;total+=z*(z-1)/2;r+=a*(b+d);p+=(a+b)*d;op+=a*d;readBoth+=(b+d)>1;
    }
    f<<m<<','<<boundary<<','<<level<<','<<tied<<','<<n<<','<<count.size()<<','<<total<<','<<r<<','<<p<<','<<op<<','<<distinct<<','<<readBoth<<'\n';
 }
}
int main(int argc,char**argv){
 int m=stoi(argv[1]);
 auto xs=load("../061/raw/M"+to_string(m)+"absentConfirmON-"+(m==6?"4":"3")+".csv");
 assert(xs.size()==36000);
 ofstream f("tmp/"+to_string(m)+".groups"),p("tmp/"+to_string(m)+".phase"),z("tmp/"+to_string(m)+".guard");
 Graph g,base;
 vector<Graph> v(xs.size()),w(xs.size()),before(xs.size());vector<int> labels(xs.size(),-1);
 int inert=0,diff=0,neutral=0,read=0;
 for(int t=0;t<36000;t++){
    auto [x,a,j]=xs[t];auto prev=g;
    auto apply=[&](B y){
        auto h=g;stepG(g,y,m);stepG(h,y,0);
        if(same(g,h))inert++;else diff++;
        auto b=base;step52(b,39,pulse(y),"absentConfirm");stepG(base,y,0);assert(same(b,base));
    };
    apply(x);auto proposal=g;
    auto real=vote(g,j),hidden=vote(g,j,true);assert(real.pick==a);
    apply(bit(a));
    if(!openC(proposal)){
        Graph h=prev;stepG(h,x,m);auto u=vote(h,j,true);stepG(h,bit(u.pick),m);
        assert(u==real&&same(h,g));neutral++;
    }
    if(t==35999||!has(proposal))continue;
    B y=xs[t+1].x;assert(!(y&32)&&has(g));
    auto response=g;stepG(response,y,m);
    before[t]=proposal;v[t]=g;w[t]=response;
    labels[t]=!openC(proposal)?0:real.pick==hidden.pick?1:2;
    if(!labels[t])continue;
    read++;
    Graph off=proposal;stepG(off,16,0);
    assert(a==4&&openC(off)==openC(g));
    auto empty=proposal;stepG(empty,0,m);
    assert(openC(empty)==openC(g));
    bool pre=miss(proposal,16),post=miss(g,y);
    assert(pre==bool(proposal.f[0]&16));assert(!openC(g)==bool(via(proposal,4,5)));
    assert(post==bool(y&&openC(g)));
    auto missG=proposal;stepG(missG,16,m,"missConfirm");
    auto m2=g;stepG(m2,y,m,"missConfirm");
    assert(!has(missG)==pre&&!has(m2)==post);
    auto no=off;stepG(no,y,m);
    bool e=via(g,0,5)&16;
    assert(e==openC(g)&&miss(off,y)==post);
    p<<m<<','<<t<<','<<labels[t]<<','<<pre<<','<<bool(y)<<','<<!openC(g)<<','<<e<<','<<post<<','<<openC(response)<<','<<openC(no)<<','<<pc(via(proposal,4,5))<<','<<bool(via(proposal,4,5)&1)<<'\n';
 }
 groups(m,0,v,xs,before,labels,f);groups(m,1,w,xs,before,labels,f);
 z<<m<<','<<inert<<','<<diff<<','<<neutral<<','<<read<<",72000\n";
}
