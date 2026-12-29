#include "audit.hpp"
// Same measured approach, two different stored states, all 16 pulse substitutions.
int main(){
 ifstream f("tmp/multi");int s,t,k,a[4];B x[2][4];
 while(f>>s>>t>>k){
    for(int i=0;i<4;i++)f>>x[0][i]>>x[1][i]>>a[i];
    if(s==3&&t==21511&&k==6)break;
 }
 assert(f&&t==21511);
 ifstream d("tmp/6.bin",ios::binary);
 cout<<"donorT,removedAt,pivots,open,pick,hidden,positive,negative\n";
 for(int h:{14858,15303}){
    d.seekg((h-14835L)*(sizeof(Graph)+sizeof(int)));
    Graph before;int j;d.read((char*)&before,sizeof before);d.read((char*)&j,sizeof j);
    assert(d&&has(before));
    for(int mask=0;mask<16;mask++){
        auto g=before;
        for(int i=0;i<3;i++){stepG(g,x[(mask>>i)&1][i],6);stepG(g,bit(a[i]),6);}
        B via45=via(g,4,5);stepG(g,x[mask>>3][3],6);
        auto v=vote(g,j),u=vote(g,j,true);
        assert((v.pick==4)==((mask&1)==(h==15303)));
        cout<<h<<','<<mask<<','<<via45<<','<<openC(g)<<','<<v.pick<<','<<u.pick<<','<<v.plus<<','<<v.minus<<'\n';
    }
 }
}
