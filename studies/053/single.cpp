#define MIN_READ
#include "read.cpp"
}
string show(const R&r){
 string s;
 for(int j=0;j<n;j++)EACH(k,r[j])s+=to_string(j)+to_string(k)+"_";
 return s;
}
R minus53(R a,const R&b){for(int i=0;i<n;i++)a[i]&=~b[i];return a;}
int main(int argc,char**argv){
 int event=argc>1?stoi(argv[1]):80;
 ofstream o("single.csv"),tr("trace.csv");
 o<<"mode,t,k,first,second,lostP,upDiff,downDiff,stateDiff,Lfinal,masks,clean,strict,fixed\n";
 tr<<"t,I,Pminus,Pplus,Gminus,Gplus,Fminus,Fplus,up0,up1,down0,down1,L0,L1\n";
 B prev=0;vector<R> obs;
 for(B v:scene53.tape()){obs.push_back(edges(prev,v,false));prev=v;}
 Graph baseG,alt;
 for(int t=0;t<266;t++){
   R i=t<138?obs[t]:R{};
   if(t<138)EACH(k,baseG.longer[0]&~baseG.derived[0]&S){
     for(string m:{"both","Ponly","first","second","update","output"}){
       Stats stat;Graph g=baseG;tick(g,i,bit(k),m,stat);
       for(int j=t+1;j<138;j++)step52(g,n,obs[j],arm);
       wait51(g,arm);Probe p(g,arm,scene53);auto h=g;step52(h,n,{},arm);
       o<<m<<','<<t<<','<<k<<','<<stat.first<<','<<stat.second<<','<<stat.lostP<<','<<stat.deltaUp<<','<<stat.deltaDown<<','<<stat.stateDiff<<','<<((g.longer[0]&~g.derived[0]&S)>>3)<<','<<p.masks<<','<<p.clean<<','<<(p.masks=="0:1:2/0:1:2")<<','<<same(h,g)<<'\n';
     }
   }
   auto p=baseG.infer(law),q=alt.infer(law);
   Stats stat;
   auto d=step52(baseG,n,i,arm);
   auto e=changes(project52(alt),n,i,true,false);
   for(int j=0;j<n;j++)e.demote[j]&=alt.longer[j]&alt.derived[j];
   if(t==event){
     for(int a=0;a<n;a++)EACH(b,alt.g[a])EACH(c,alt.g[b]&~bit(a))
       if(((a==0&&b==5)||(b==0&&c==5))&&bool(alt.f[a]&bit(b))!=bool(alt.f[b]&bit(c)))cerr<<a<<b<<c<<" ";
     q=enumerate53(alt,32,32,stat).p;
     tick(alt,i,32,"Ponly",stat);
   }else step52(alt,n,i,arm);
   if(t>=event&&(t<138||t==265)){
     tr<<t<<','<<show(i);
     for(auto x:{pair{p,q},pair{baseG.g,alt.g},pair{baseG.f,alt.f}})tr<<','<<show(minus53(x.first,x.second))<<','<<show(minus53(x.second,x.first));
     tr<<','<<show(d.promote)<<','<<show(e.promote)<<','<<show(d.demote)<<','<<show(e.demote)<<','<<show(minus53(baseG.longer,baseG.derived))<<','<<show(minus53(alt.longer,alt.derived))<<'\n';
   }
 }
 auto h=alt;step52(h,n,{},arm);
 assert(same(h,alt)&&Probe(alt,arm,scene53).masks=="0:1:2/0:1:2");
}
