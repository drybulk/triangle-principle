#define RAW_LIB
#include "raw.cpp"
// Bijections of the four sensory symbols and two ways of swapping the action.
// These cuts precede any L. Confirm the original no-cut trajectory each tick.
int main(){
    ofstream out("path.csv");out<<"condition,n,signal,noise,backward\n";
    for(string condition:{"baseline","removeBackground","cutZX","cutXZ","cutRestX","cutUX"}){
        Labels y=normal;int trials=0,h=0,f=0,b=0;
        do{
            for(int u:{0,1}){
                int a=u+1,x=y[u],z=y[2];
                Tape t(6);scene(t,0,u,0,1,condition=="removeBackground"?"none":"locked",y);
                Graph g;
                for(int j=0;j<6;j++){
                    R i=edges(j?t[j-1]:0,t[j],false);
                    auto p=g.infer(law);
                    if(j==3&&condition=="cutZX"){assert(p[z]&bit(x));p[z]&=~bit(x);}
                    if(j==3&&condition=="cutXZ"){assert(p[x]&bit(z));p[x]&=~bit(z);}
                    if(j==4&&condition=="cutRestX"){assert(p[0]&bit(x));p[0]&=~bit(x);}
                    if(j==5&&condition=="cutUX"){assert(p[a]&bit(x));p[a]&=~bit(x);}
                    Graph orig=g;step47(orig,n,i,"pin");g.write(law,p,i);
                    assert(g.longer==R{});
                    if(condition=="baseline")assert(orig.g==g.g&&orig.f==g.f);
                }
                trials++;h+=!!(g.g[a]&bit(x));f+=!!(g.g[a]&bit(z));b+=!!(g.g[x]&bit(a));
            }
        }while(next_permutation(y.begin(),y.end()));
        out<<condition<<','<<trials<<','<<h<<','<<f<<','<<b<<'\n';
    }
}
