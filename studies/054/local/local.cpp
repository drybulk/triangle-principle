#define MIN_READ
#include "../../053/read.cpp"
}
using namespace std;
using Seq=array<int,7>;
struct Score {
  int n=0,readOnly=0,hideOnly=0,both=0,neither=0,nonfixed=0;
  void add(bool r,bool h,bool stable=true){
    ++n; nonfixed+=!stable;
    if(r&&h)++both;else if(r)++readOnly;else if(h)++hideOnly;else ++neither;
  }
  void write(ostream&o)const{
    assert(n==readOnly+hideOnly+both+neither);
    o<<n<<','<<readOnly<<','<<hideOnly<<','<<both<<','<<neither<<','<<nonfixed<<'\n';
  }
};
string tok(const Graph&g,int a,int b,bool life=true){
 if(!(g.g[a]&bit(b)))return "_";
 int j=bool(g.derived[a]&bit(b))+2*bool(g.longer[a]&bit(b));
 return string(1,"ODLC"[j])+(life?to_string(g.life[a][b]):"")+((g.f[a]&bit(b))?"+":"-");
}
struct Names {
 string source,scope;int rule;
 bool operator<(const Names&k)const{return tie(source,scope,rule)<tie(k.source,k.scope,k.rule);}
};
struct Summary {
 Score score;
 int triggered=0,ncut=0,maskdiff=0;
 void add(const Probe&r,const Probe&h,int cuts,bool settled){
   triggered+=cuts>0;ncut+=cuts;maskdiff+=r.masks!=h.masks;
   score.add(r.clean,h.clean,settled);
 }
};
struct Result{
 string m;bool clean,strict,fixed;
};
Result finish(Graph g){
 wait51(g,arm);
 auto h=g;step52(h,n,{},arm);
 Probe p(g,arm,scene53);
 return {p.masks,bool(p.clean),p.masks=="0:1:2/0:1:2",same(g,h)};
}
string code(const Seq&v){string s;for(int i:v)s+=char('0'+i);return s;}
map<string,Score> totals;
ofstream trace("trigger.csv");
map<string,Score> stricts;
map<string,vector<pair<string,int>>> bybag;
map<Names,Summary> rules;
ofstream examples("witness.csv");
Graph before,read80,hide80;
void fork80(){
 auto t=scene53.tape();B p=0;
 for(int j=0;j<80;j++){step52(before,n,edges(p,t[j],false),arm);p=t[j];}
 assert(!p&&!t[80]);
 Stats s;
 read80=hide80=before;
 step52(read80,n,{},arm);
 tick(hide80,{},bit(5),"Ponly",s);
 assert(s.first==0&&s.second==1&&s.lostP==1);
 assert(read80.g==hide80.g&&read80.derived==hide80.derived&&read80.longer==hide80.longer);
 assert(memcmp(read80.life,hide80.life,sizeof read80.life)==0);
 auto restored=hide80;restored.f[4]|=bit(5);assert(same(restored,read80));
 assert(tok(before,4,0)=="L32-"&&tok(before,0,5)=="L32+"&&tok(before,4,5)=="D3-");
 assert(tok(before,0,4)=="D4+"&&tok(before,5,0)=="L32-"&&tok(before,5,4)=="D4+");
}
pair<Result,Result> run(const Seq&s,Seq offset={}){
 Tape t(57);
 for(int j=0;j<7;j++){int u=s[j];scene(t,9*j+offset[j],u/2,u%2,1,"early");}
 Graph r=read80,h=hide80;
 B p=0;
 for(B v:t){
   auto i=edges(p,v,false);p=v;
   step52(r,n,i,arm);step52(h,n,i,arm);
 }
 return {finish(r),finish(h)};
}
void record(string k,const Result&r,const Result&h){
 totals[k].add(r.clean,h.clean,r.fixed&&h.fixed);
 stricts[k].add(r.strict,h.strict,r.fixed&&h.fixed);
}
void show(string k,const Seq&s,const Seq&off,const Result&r,const Result&h){
 examples<<k<<",s"<<code(s);
 for(int j=0;j<7;j++)examples<<','<<81+9*j+off[j];
 examples<<','<<r.m<<','<<h.m<<','<<r.fixed<<','<<h.fixed<<'\n';
}
// Count independent eligibility; mask only uniquely supported conclusions.
// Empty external tick: intact C/L transitions are independent of witness filtering.
R filter(const Graph&g,int level,int&cuts){
 R multi{};
 auto p=g.infer(law,nullptr,&multi);
 if(!level)return p;
 for(int a=0;a<n;a++)EACH(b,g.longer[a]&~g.derived[a]&~g.f[a])
  EACH(c,g.longer[b]&~g.derived[b]&g.f[b]&~multi[a]&~bit(a)){
    if(level>=2 && tok(g,a,c,false)!="D-")continue;
    if(level>=3 && (tok(g,b,a,false)!="D+"||tok(g,c,b,false)!="L-"||tok(g,c,a,false)!="D+"))continue;
    if(level>=4 && (g.life[a][c]!=3||g.life[b][a]!=4||g.life[c][a]!=4))continue;
    assert(p[a]&bit(c));p[a]&=~bit(c);cuts++;
  }
 return p;
}
void gated(Graph&g,const R&i,int level,int&cuts){
 if(size51(i)){step52(g,n,i,arm);return;}
 auto p=filter(g,level,cuts);
 Graph f=project52(g);
 f.write(law,p,{});
 for(int j=0;j<n;j++){
   EACH(k,f.longer[j])f.life[j][k]=32;
   f.derived[j]|=g.derived[j]&g.longer[j];
 }
 g=f;
}
void apply(const Tape&t,Case z,string group,string scope,bool detail=false){
 Graph ref;array<Graph,5> gs;int cuts[5]{};
 B p=0;
 int j=0;
 for(B now:t){
   R i=edges(p,now,false);p=now;
   if((group=="last"||group=="future")&&z.order==Order{0,1,2,3}&&j==80){
      assert(same(ref,before));assert(same(gs[4],before)&&cuts[4]==0);
   }
   step52(ref,n,i,arm);
   for(int level=0;level<5;level++){
     auto old=cuts[level];gated(gs[level],i,level,cuts[level]);
     if(detail&&level==4&&cuts[level]>old)trace<<j<<','<<cuts[level]-old<<','<<same(gs[level],hide80)<<'\n';
   }
   assert(same(gs[0],ref));
   j++;
 }
 // Includes all 128 autonomous ticks; query with the unchanged ordinary readout.
 for(int k=0;k<128;k++){
   step52(ref,n,{},arm);
   for(int level=0;level<5;level++)gated(gs[level],{},level,cuts[level]);
   assert(same(gs[0],ref));
 }
 Probe p0(ref,arm,z);
 for(int level=0;level<5;level++){
   Probe p1(gs[level],arm,z);Graph f=gs[level];int dummy=0;
   gated(f,{},level,dummy);
   Graph h=ref;step52(h,n,{},arm);
   rules[{group,scope,level}].add(p0,p1,cuts[level],same(f,gs[level])&&same(h,ref));
 }
}
bool orbit(const Order&o){return o[1]==(o[0]^1)&&o[2]==(o[0]^2)&&o[3]==(o[0]^3);}
int main(){
 fork80();
 for(int level=1;level<=4;level++){
   int c=0;Graph g=before;gated(g,{},level,c);
   cerr<<"local "<<level<<' '<<c<<" same as hide "<<same(g,hide80)<<'\n';
 }
 examples<<"kind,suffix,t1,t2,t3,t4,t5,t6,t7,read,hide,fixedRead,fixedHide\n";
 const Seq ref{1,2,3,0,1,2,3};
 trace<<"t,cuts,sameAsSingle80\n";
 for(int k=0;k<16384;k++){
  Seq s;int count[4]={1,0,0,0};
  for(int j=0;j<7;j++){s[j]=(k>>(2*(6-j)))%4;count[s[j]]++;}
  auto [r,h]=run(s);
  record("all",r,h);
  if(r.fixed&&h.fixed)record("fixed",r,h);
  auto t=scene53.tape();fill(t.begin()+81,t.end(),0);
  for(int j=0;j<7;j++)scene(t,81+9*j,s[j]/2,s[j]%2,1,"early");
  apply(t,scene53,"future","all");
  if(code(s)=="0221013")assert(r.strict&&!h.clean&&r.fixed&&h.fixed);
  if(code(s)=="0221103")assert(h.strict&&!r.clean&&r.fixed&&h.fixed);
  if(*max_element(count,count+4)==2)record("balanced",r,h);
  if(s[0]==1&&s[1]==2&&s[2]==3&&s[3]!=s[4]&&s[3]!=s[5]&&s[3]!=s[6]&&s[4]!=s[5]&&s[4]!=s[6]&&s[5]!=s[6])
     record("lastOnly",r,h);
  if(r.clean||h.clean)show("order",s,{},r,h);
  string key=code(s);sort(key.begin(),key.end());bybag[key].push_back({code(s),2*r.clean+h.clean});
  if(s==ref)assert(!r.clean&&h.strict&&r.fixed&&h.fixed);
 }
 int mixed=0;
 ofstream bags("bags.csv");bags<<"bag,n,readOnly,hideOnly,both,neither,readOnlyExample,hideOnlyExample\n";
 for(auto&[bag,v]:bybag){
  int c[4]{};string w[4];
  for(auto&[s,b]:v){c[b]++;if(w[b].empty())w[b]="s"+s;}
  mixed+=(c[1]&&c[2]);
  bags<<"b"<<bag<<','<<v.size()<<','<<c[2]<<','<<c[1]<<','<<c[3]<<','<<c[0]<<','<<w[2]<<','<<w[1]<<'\n';
 }
 cerr<<"mixed bags "<<mixed<<'/'<<bybag.size()<<endl;
 for(int k=0;k<243;k++){
  Seq d{};int u=k;
  for(int j=1;j<=5;j++){d[j]=u%3-1;u/=3;}
  auto [r,h]=run(ref,d);
  record("time",r,h);
  if(r.clean||h.clean)show("time",ref,d,r,h);
 }
 ofstream out("fork.csv");out<<"scope,score,n,readOnly,hideOnly,both,neither,nonfixedEither\n";
 for(auto&[k,s]:totals){out<<k<<",clean,";s.write(out);out<<k<<",strict,";stricts[k].write(out);}
 Order o{0,1,2,3};
 do{
    Case z{"early",1,9,4,o};
    auto t=z.tape();Order last{0,1,2,3};
    do{
       auto e=Case{"early",1,9,1,last}.tape();copy(e.begin(),e.end(),t.end()-e.size());
       apply(t,z,"last",orbit(o)?"orbit":"other");
    }while(next_permutation(last.begin(),last.end()));
    for(string noise:{"early","locked","none"})for(int lag:{0,1,2})for(int gap:{5,9,17})for(int laps:{1,4}){
      Case v{noise,lag,gap,laps,o};
      bool match=noise=="early"&&lag==1&&gap==9&&laps==4;
      apply(v.tape(),v,"natural",match?"sameGrid":"other",match&&o==Order{0,1,2,3});
    }
 }while(next_permutation(o.begin(),o.end()));
 ofstream ro("rules.csv");ro<<"world,scope,level,triggered,cuts,maskdiff,n,readOnly,hideOnly,both,neither,nonfixedEither\n";
 for(auto&[k,s]:rules){
    ro<<k.source<<','<<k.scope<<','<<k.rule<<','<<s.triggered<<','<<s.ncut<<','<<s.maskdiff<<',';
    s.score.write(ro);
 }
}
