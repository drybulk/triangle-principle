#include "audit.hpp"
int main(int argc,char**argv){
 int m=stoi(argv[1]),len=stoi(argv[2]);
 string kind=len==1?"single":"multi";
 ifstream scenes("tmp/"+kind);
 ifstream donor("tmp/"+to_string(m)+".bin",ios::binary);
 ofstream examples("tmp/"+kind+to_string(m)+".sample");
 int seed,t,group;
 while(scenes>>seed>>t>>group){
    B x[2][4]{};int a[4];bool diff=false;
    for(int j=0;j<len;j++){scenes>>x[0][j]>>x[1][j]>>a[j];diff|=x[0][j]!=x[1][j];}
    donor.clear();donor.seekg(0);
    Graph from;int k;
    int n=0,op[2]{},piv[2]{},four[2]{},off[2]{},flip=0,alt=0,votes=0,opened=0,gain=0,loss=0,early=0,onlyP=0,onlyR=0,anyW=0,scoreP=0,scoreR=0,neutral=0,first=0;
    while(donor.read((char*)&from,sizeof from)){
        donor.read((char*)&k,sizeof k);n++;assert(has(from));
        Graph g[2]={from,from};
        Vote v[2],u[2];bool prior=false,wdiff=false;
        int tie0=k;
        // The common tie order is taken at the donor decision. Earlier actions
        // are externally clamped, their proposals are only a diagnostic.
        for(int j=0;j<len;j++){
            for(int b:{0,1}){
                stepG(g[b],x[b][j],m);
                v[b]=vote(g[b],tie0);
                assert(has(g[b]));
                if(j==len-1)u[b]=vote(g[b],tie0,true);
            }
            wdiff|=via(g[0],4,5)!=via(g[1],4,5);
            if(j<len-1){
                prior|=v[0].pick!=v[1].pick;
                for(auto &z:g)stepG(z,bit(a[j]),m);
                wdiff|=via(g[0],4,5)!=via(g[1],4,5);
            }
        }
        if(!diff){assert(!memcmp(g,g+1,sizeof(Graph))&&v[0]==v[1]&&u[0]==u[1]);neutral++;}
        anyW+=wdiff;early+=prior;
        bool pivotal[2];
        for(int b:{0,1}){
            op[b]+=openC(g[b]);pivotal[b]=v[b].pick!=u[b].pick;
            piv[b]+=pivotal[b];four[b]+=v[b].pick==4;off[b]+=u[b].pick==4;
            if(!openC(g[b]))assert(!pivotal[b]&&u[b]==v[b]);
        }
        opened+=openC(g[0])!=openC(g[1]);
        votes+=!(v[0]==v[1]);flip+=v[0].pick!=v[1].pick;alt+=u[0].pick!=u[1].pick;
        gain+=v[0].pick==4&&v[1].pick!=4;loss+=v[0].pick!=4&&v[1].pick==4;
        onlyP+=pivotal[0]&&!pivotal[1];onlyR+=!pivotal[0]&&pivotal[1];
        // Effect on 4 with all four possible cyclic tie starts, measured in quarters.
        for(int j=0;j<4;j++){
            int d[2];
            for(int b:{0,1})d[b]=(vote(g[b],j).pick==4)-(vote(g[b],j,true).pick==4);
            scoreP+=max(0,d[0]-d[1]);scoreR+=max(0,d[1]-d[0]);
        }
        if(v[0].pick!=v[1].pick){
            int sign=v[0].pick==4?1:v[1].pick==4?2:4;
            if(!(sign&first)){
                examples<<m<<','<<seed<<','<<t<<','<<group<<','<<(m==6?14834:21528)+n<<','<<k+1;
                for(int b:{0,1})examples<<','<<openC(g[b])<<','<<v[b].pick<<','<<u[b].pick;
                examples<<'\n';first|=sign;
            }
        }
    }
    assert(n==(m==6?21165:14471));
    cout<<m<<','<<seed<<','<<t<<','<<group<<','<<n<<','<<diff<<','<<neutral<<','<<anyW<<','<<early<<','<<opened<<','<<votes<<','<<flip<<','<<alt<<','<<gain<<','<<loss<<','<<onlyP<<','<<onlyR<<','<<scoreP<<','<<scoreR;
    for(int i:{0,1})cout<<','<<op[i]<<','<<piv[i]<<','<<four[i]<<','<<off[i];
    cout<<endl;
 }
}
