#include "../061/audit.hpp"
int main(){
 cout<<"mode,action,n,open,offOpen,closedByContact,openedByContact,hubOnly,otherOnly,both,identical\n";
 for(int m:{6,7}){
    auto xs=load("../061/raw/M"+to_string(m)+"absentConfirmON-"+(m==6?"4":"3")+".csv");
    Graph g;long c[5][9]{};
    for(int t=0;t<35999;t++){
        bool held=has(g);
        stepG(g,xs[t].x,m);
        if(held)for(int a=1;a<=4;a++){
            auto p=g,q=g;
            stepG(p,bit(a),m);stepG(q,bit(a),0);
            assert(p.g==q.g&&p.longer==q.longer&&p.derived==q.derived);
            B y=via(p,4,5),z=via(q,4,5);auto &r=c[a];
            r[0]++;r[1]+=!y;r[2]+=!z;r[3]+=y&&!z;r[4]+=!y&&z;
            if(y&&!z){
                if(a==4){
                    if(y&1)assert((q.f[0]&32)&&!(p.f[0]&32)&&(p.f[4]&1));
                    EACH(b,y&~B(1))assert((q.f[4]&bit(b))&&!(p.f[4]&bit(b))&&(p.f[b]&32));
                }
                r[5]+=y==1;r[6]+=!(y&1);r[7]+=(y&1)&&y!=1;
            }
            r[8]+=!memcmp(&p,&q,sizeof p);
        }
        stepG(g,bit(xs[t].a),m);
    }
    for(int a=1;a<=4;a++){cout<<m<<','<<a;for(auto v:c[a])cout<<','<<v;cout<<'\n';}
 }
}
