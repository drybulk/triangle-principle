#include "fold.hpp"
const B I=mask(48)^63;
int rectangle(const G&g,int type){
 int v=0;
 EACH(m,I){
  if(!(g.g[m]&32)||(type==1&&!(g.longer[m]&32))||(type==2&&!quiet66(g,m,5)))continue;
  auto&row=type==2?g.f:g.g;
  for(int j=0;j<4;j++)if(row[3+j/2]&row[1+j%2]&bit(m))v|=1<<j;
 }
 return v;
}
int main(){
 cout<<"k,mode,law,phase,link,wait,half,view,exact,reverse,full,stable,spans,lasting,strictBefore,cutChanged,shared\n";
 for(int k:{1,2})for(int m:{6,7})for(string law:{"missConfirm","absentConfirm"})for(int ph:{0,1,2})for(int link:{0,1})for(int wait:{1,4,16}){
   Core q{6,m,k,law};
   struct Row{int hit=0,rev=0,full=0,stable=0,spans=0,lasting=0,before=0,cut=0,shared=0;};
   Row r[2][4]{};
   for(int seed=0;seed<24;seed++){
    Packed state;mt19937 rng(45100+seed);
    int arr[4],st[4]{};bool correct[4]{},steady[4]{},cur[4]{};
    for(int t=0;t<64;t++){
     if(t%4==0){
       iota(arr,arr+4,0);for(int j=3;j>0;j--)swap(arr[j],arr[rng()%(j+1)]);
     }
     G g=unpack(state);
     int h=t/32,goal=h?6:9,j=arr[t%4];
     int v[]={rectangle(g,0),rectangle(g,1),rectangle(g,2),0};
     B who[4]{};
     for(int l=0;l<4;l++){
       int s=3+l/2,a=1+l%2;
       G b=g;
       if(ph!=1)q.tick(b,pulses(!ph?bit(s):0));
       auto x=pulses(bit(a)|(ph?bit(s):0));if(link)x[s]|=bit(a);
       q.tick(b,x);who[l]=join66(b,s,a,5,I);
       if(who[l])v[3]|=1<<l;
       if(j==l){q.tick(b,pulses((goal&bit(l))?32:0));for(int d=0;d<wait;d++)q.tick(b,{});state=pack(b);}
     }
     if(v[3]==goal){
        auto&z=r[h][3];z.before+=v[0]==goal;
        z.shared+=!!(who[h]&who[3-h]);
        int cell=h?1:3; // a1 winner, fixed tie order a0,a1
        B b=who[cell];
        b&=b-1;z.cut+=!b;
     }
     for(int l=0;l<4;l++){
       auto &z=r[h][l];
       if(!(t%32)){st[l]=0;cur[l]=false;}
       if(v[l]==goal){
          z.hit++;if(!h)correct[l]=true;
          if(h&&!cur[l])z.spans+=correct[l];
          if(++st[l]==4){z.stable++;if(!h)steady[l]=true;else z.lasting+=steady[l];}
          cur[l]=true;
       }else st[l]=0;
       z.rev+=v[l]==(goal^15);z.full+=v[l]==15;
     }
    }
   }
   for(int h=0;h<2;h++)for(int l=0;l<4;l++){
     auto z=r[h][l];cout<<k<<','<<m<<','<<law<<','<<ph<<','<<link<<','<<wait<<','<<h<<','<<l<<','<<z.hit<<','<<z.rev<<','<<z.full<<','<<z.stable<<','<<z.spans<<','<<z.lasting<<','<<z.before<<','<<z.cut<<','<<z.shared<<'\n';
   }
 }
}
