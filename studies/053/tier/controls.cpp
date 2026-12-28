#include "../../052/test.hpp"
const vector<string> names={"pin","cueConfirm","missConfirm","absentConfirm"};
int movement(const Graph&g){return size51(g.f)%3;}
struct Record{
 Graph g;
 int up=0,down=0,confirm=0,inactive=0,motor=0,storage=0,front=0,first=0,vsCue=0,vsCueG=0;
 int muteSound=0,muteSpeed=0,alias=0;
 void write(ostream&o){
    o<<','<<up<<','<<down<<','<<confirm<<','<<inactive<<','<<storage<<','<<front<<','<<motor<<','<<first<<','<<vsCueG<<','<<vsCue<<','<<muteSound<<','<<muteSpeed<<','<<alias<<'\n';
 }
};
struct Control{
 Record rec[4];Graph cue,upOff[4],downOff[4];
 void tick(const R&i,int N,int t,int split=0,const string &source="",int* raw=nullptr){
   step52(cue,N,i,"cue");
   for(int j=0;j<4;j++){
     auto &z=rec[j];auto &g=z.g;auto old=g;
     auto delta=step52(g,N,i,names[j]);
     int up=size51(delta.promote),down=size51(delta.demote),confirmed=0;
     for(int k=0;k<N;k++)confirmed+=countB(old.derived[k]&old.longer[k]&g.longer[k]&~g.derived[k]);
     z.up+=up;z.down+=down;z.confirm+=confirmed;z.inactive+=!up&&!down;
     if(j){
       step52(upOff[j],N,i,names[j],false,true);
       step52(downOff[j],N,i,names[j],true,false);
       assert(same(upOff[j],rec[0].g));
       assert(same(downOff[j],rec[1].g)&&same(project52(downOff[j]),cue));
     }
     if(!split)continue;
     if(source==names[j]){
        int c=0;for(int k=0;k<N;k++)c+=countB(g.longer[k]&g.derived[k]);
        int test[]={down,up,size51(g.g),size51(g.f),c,size51(i),size51(g.longer)-c,confirmed};
        assert(equal(test,test+8,raw));
     }
     int sound=0,speed=0;
     for(int k=0;k<N;k++){
       assert(!(g.g[k]&(k<split?~(bit(split)-1):bit(split)-1)));
       (k<split?sound:speed)+=countB(g.f[k]);
     }
     // Components never meet. Muting one from birth leaves exactly the other.
     z.muteSound+=sound%3!=0;z.muteSpeed+=speed%3!=0;
     auto&pin=rec[0].g;
     z.storage+=g.g!=pin.g;z.front+=g.f!=pin.f;
     if(movement(g)!=movement(pin)){z.motor++;if(!z.first)z.first=t;}
     else if(g.f!=pin.f)z.alias++;
     z.vsCue+=movement(g)!=movement(cue);z.vsCueG+=g.g!=cue.g;
   }
 }
};
int main(int argc,char**argv){
 int ticks=argc>1?atoi(argv[1]):36000;
 ofstream out(argc>1?"/tmp/replay53.csv":"controls.csv");
 out<<"source,seed,ticks,arm,up,down,confirm,noUpDown,GdiffPin,FdiffPin,motorDiffPin,firstDiffPin1,GdiffCue,motorDiffCue,muteSound,muteSpeed,aliasPin\n";
 for(string a:{"pin","cueConfirm","missConfirm","absentConfirm","random"})for(int seed:{3,4,5}){
   ifstream in("raw/"+a+"-"+to_string(seed)+".txt");
   Control ctrl;int p=-1,q=-1;
   for(int t=1;t<=ticks;t++){
      int s,v,raw[8];in>>s>>v;for(int&x:raw)in>>x;assert(in);
      R i{};if(p>=0&&p!=s)i[p]=bit(s);if(q>=0&&q!=v)i[q]=bit(v);
      ctrl.tick(i,26,t,17,a,raw);p=s;q=v;
      if(t==12000||t==ticks)for(int j=0;j<4;j++){
         out<<a<<','<<seed<<','<<t<<','<<names[j];ctrl.rec[j].write(out);
      }
   }
 }
 if(argc>1)return 0;
 ofstream a("../rollback.csv");a<<"arm,ticks,up,down,confirm,noUpDown\n";
 int T=0;Record sum[4];
 for(string noise:{"none","early","locked"})for(int l=0;l<3;l++)for(int gap:{5,9,17})for(int laps:{1,4}){
  Order r{0,1,2,3};
  do{
   Control ctrl;B p=0;auto tape=Case{noise,l,gap,laps,r}.tape();tape.resize(tape.size()+128);
   for(B v:tape){ctrl.tick(edges(p,v,false),n,++T);p=v;}
   for(int j=0;j<4;j++){
    auto&z=ctrl.rec[j];auto&u=sum[j];u.up+=z.up;u.down+=z.down;u.confirm+=z.confirm;u.inactive+=z.inactive;
   }
  }while(next_permutation(r.begin(),r.end()));
 }
 for(int j=0;j<4;j++){auto&z=sum[j];a<<names[j]<<','<<T<<','<<z.up<<','<<z.down<<','<<z.confirm<<','<<z.inactive<<'\n';}
}
