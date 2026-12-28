#include "graph.cpp"
#include <iostream>
// State fixtures only. No world results are inferred from these tests.
int main(){
 Graph h;
 h.g[0]=h.f[0]=bit(2);h.life[0][2]=8;
 h.g[2]=h.derived[2]=bit(5);h.life[2][5]=4;
 auto trial=[](Graph g,const char *arm,B x,int mode){
    int r[11]{};decide(&g,arm,x,0,mode,r);
    return std::make_pair(g,std::array<int,6>{r[0],r[1],r[2],r[3],r[4],r[5]});
 };
 auto equal=[](auto u,auto v){assert(!memcmp(&u.first,&v.first,sizeof(Graph))&&u.second==v.second);};
 auto on=trial(h,"missConfirm",32,0);
 assert(on.second[4]==1&&on.second[0]==2&&on.second[1]==2&&on.second[3]==1);
 equal(trial(h,"missConfirm",32,1),trial(h,"pin",32,0));
 // A competing first premise suppresses promotion.
 auto z=h;z.g[0]|=bit(3);z.f[0]|=bit(3);z.life[0][3]=8;
 z.g[3]=z.derived[3]=bit(5);z.life[3][5]=4;
 assert(!trial(z,"missConfirm",32,0).second[4]);
 // Quiet action 2->positive C, action 3->positive D. No activation source at 0.
 auto p=z;p.g[0]=p.f[0]=0;p.life[0][2]=p.life[0][3]=0;
 p.longer[2]=bit(5);p.life[2][5]=32;
 assert(trial(p,"cueConfirm",0,0).second[1]==2);
 p.longer[2]=0;p.life[2][5]=4;
 assert(trial(p,"cueConfirm",0,0).second[1]==6);
 for(auto a:{"missConfirm","absentConfirm"}){
   auto q=h;q.longer[2]=bit(5);q.life[2][5]=32;
   bool miss=a[0]=='m';if(!miss)q.f[0]=0;
   B x=miss?bit(7):bit(5);
   assert(trial(q,a,x,0).second[5]==1);
   equal(trial(q,a,x,2),trial(q,"cueConfirm",x,0));
 }
 std::cout<<"ok\n";
}
