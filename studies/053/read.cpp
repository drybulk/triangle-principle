#include "../052/test.hpp"
// Observer-only interventions, times numbered from the initial action at 0.
namespace {
const Case scene53{"early",1,9,4,{0,1,2,3}};
const string arm="missConfirm";
struct Stats{int touched=0,hidden=0,first=0,second=0,lostP=0,deltaUp=0,deltaDown=0,stateDiff=0;};
struct Paths{R p{},multi{};};
Paths enumerate53(const Graph&g,B first,B second,Stats& stats){
 Paths h;
 for(int a=0;a<n;a++)EACH(b,g.g[a])EACH(c,g.g[b]&~bit(a)){
  if(bool(g.f[a]&bit(b))==bool(g.f[b]&bit(c)))continue;
  if(a==0&&(first&bit(b))){++stats.first;continue;}
  if(b==0&&(second&bit(c))){++stats.second;continue;}
  h.multi[a]|=h.p[a]&bit(c);
  h.p[a]|=bit(c);
 }
 return h;
}
void tick(Graph&g,const R&i,B mask,string mode,Stats& stat){
 B first=0,second=0;
 if(mode=="both"||mode=="first"||mode=="Ponly"||mode=="update")first=mask;
 if(mode=="both"||mode=="second"||mode=="Ponly"||mode=="update")second=mask;
 Graph before=g,flat=project52(g),ctrl=g;
 Delta50 ref=step52(ctrl,n,i,arm);
 auto paths=enumerate53(g,first,second,stat);
 auto p=g.infer(law);auto use=p;
 if(mode=="output")use[0]&=~mask;
 else if(mode!="update")use=paths.p;
 if(first==second){
  Graph view=flat;view.g[0]&=~first;view.f[0]&=~first;
  R multi{};auto verify=view.infer(law,nullptr,&multi);
  assert(verify==paths.p&&multi==paths.multi);
 }
 if(mode=="Ponly"){R full{};g.infer(law,nullptr,&full);paths.multi=full;first=second=0;}
 // Keep 52 missConfirm writes, reading only the surviving witnesses.
 Delta50 d;
 for(int a=0;a<n;a++)if(i[a])EACH(b,g.f[a]){
  if(a==0&&(first&bit(b)))continue;
  B quiet=(g.g[b]&~g.f[b])&~bit(a);
  if(!b)quiet&=~second;
  d.promote[b]|=quiet&i[a]&~paths.multi[a]&flat.derived[b];
  d.demote[b]|=quiet&~i[a]&g.longer[b]&g.derived[b];
 }
 R saveC{};
 for(int b=0;b<n;b++){
  d.promote[b]&=~i[b];d.demote[b]&=~i[b];
  saveC[b]=(g.derived[b]&g.longer[b]&~i[b]&~d.demote[b])|d.promote[b];
  flat.longer[b]|=d.promote[b];flat.derived[b]&=~d.promote[b];
  EACH(c,d.promote[b])flat.life[b][c]=32;
 }
 flat.write(law,use,i);
 for(int a=0;a<n;a++){
  EACH(c,flat.longer[a])flat.life[a][c]=32;
  flat.longer[a]&=~d.demote[a];
  flat.derived[a]|=saveC[a]|d.demote[a];
  EACH(c,d.demote[a])flat.life[a][c]=4;
 }
 g=flat;
 stat.lostP+=dist(p,use);stat.deltaUp+=dist(ref.promote,d.promote);stat.deltaDown+=dist(ref.demote,d.demote);
 stat.stateDiff+=!same(g,ctrl);
 if(mask==0||mode=="sham")assert(same(g,ctrl));
 if(mask){
  stat.touched+=countB(mask);
  B L=before.longer[0]&~before.derived[0];
  stat.hidden+=countB(L&mask);
  assert((g.longer[0]&~g.derived[0]&L)==L);
  EACH(j,L&mask)assert(g.life[0][j]==32&&before.life[0][j]==32);
 }
}
struct Plan{
 int x,z;
 B selected(int t,int len,int shift)const{
  B m=0;
  for(auto [start,k]:{pair{x,3},pair{101,6},pair{118,4},pair{z,5}})
   if(t>=start+shift&&t<start+shift+len)m|=bit(k);
  return m;
 }
};
vector<R> tape;
#ifndef MIN_READ
ofstream out("read.csv");
void run(Plan plan,string mode,int len=1,int shift=0){
 Graph g;Stats stat;
 for(int t=0;t<int(tape.size());t++){
  B mask=plan.selected(t,len,shift);
  if(mode=="drop"){
   if(mask){
    assert(!(mask&~(g.longer[0]&~g.derived[0])));
    g.derived[0]|=mask;
   }
   auto d=step52(g,n,tape[t],arm);assert(!(mask&~d.demote[0]));
  }else tick(g,tape[t],mask,mode,stat);
 }
 Graph h=g;wait51(h,arm);Probe p(h,arm,scene53);
 map<string,int> seen;int t=0;
 while(seen.emplace(key(g),t).second){step52(g,n,{},arm);assert(++t<200000);}
 int start=seen.at(key(g)),period=t-start,ok=0;
 for(int k=0;k<period;k++){ok+=Probe(g,arm,scene53).clean;step52(g,n,{},arm);}
 out<<plan.x<<','<<plan.z<<','<<mode<<','<<len<<','<<shift<<','<<stat.touched<<','<<stat.hidden<<','<<stat.first<<','<<stat.second<<','<<stat.lostP<<','<<stat.deltaUp<<','<<stat.deltaDown<<','<<stat.stateDiff<<','<<p.masks<<','<<p.clean<<','<<start<<','<<period<<','<<ok<<'\n';
}
ofstream hist("read_life.csv"),rev("read_query.csv");
ofstream span53("read_span.csv");
ofstream search53("read_min.csv");
using Event=pair<int,int>;
using Schedule=vector<Event>;
void minimum53(Plan plan,const vector<B>& masks){
 Graph start;for(int j=0;j<91;j++)step52(start,n,tape[j],arm);
 auto test=[&](const Schedule&s,const string&mode,bool record=false){
   Graph g=start;
   Stats st;int count=0;
   for(int t=91;t<(int)masks.size();t++){
    B m=0;while(count<(int)s.size()&&s[count].first==t)m|=bit(s[count++].second);
    R i=t<(int)tape.size()?tape[t]:R{};
    if(m){assert(!((~g.longer[0]|g.derived[0])&m));tick(g,i,m,mode,st);}
    else step52(g,n,i,arm);
   }
   Probe p(g,arm,scene53);
   bool pass=p.masks=="0:1:2/0:1:2";
   if(record){
    Graph late=g;
    wait51(late,arm,1);
    assert((g.longer[0]&S)==S&&!(g.derived[0]&S));
    search53<<plan.x<<','<<plan.z<<','<<mode<<','<<s.size()<<','<<st.first<<','<<st.second<<','<<st.lostP<<','<<st.deltaUp<<','<<st.deltaDown<<','<<p.masks<<','<<pass<<','<<same(g,late)<<',';
    for(auto [t,b]:s)search53<<t<<"_"<<b<<';';search53<<'\n';
   }
   return pass;
 };
 Schedule z;
 for(int t=91;t<(int)masks.size();t++)EACH(c,masks[t])z.emplace_back(t,c);
 for(int end=91;end<int(masks.size());end++){
    Schedule sub;
    for(auto ev:z)if(ev.first<=end)sub.push_back(ev);
    span53<<plan.x<<','<<plan.z<<','<<end<<",absence,"<<sub.size()<<','<<test(sub,"both")<<'\n';
    for(int offset:{0,5}){
        Schedule window;
        for(int t=91;t<=end;t++)EACH(k,plan.selected(t,1000,offset))window.emplace_back(t,k);
        span53<<plan.x<<','<<plan.z<<','<<end<<",from"<<offset<<','<<window.size()<<','<<test(window,"both")<<'\n';
    }
 }
 for(int end:{138,int(masks.size())-1})for(B subset=1;subset<16;subset++){
    Schedule sub;
    for(auto ev:z)if(ev.first<=end&&((subset<<3)&bit(ev.second)))sub.push_back(ev);
    span53<<plan.x<<','<<plan.z<<','<<end<<",subset"<<subset<<','<<sub.size()<<','<<test(sub,"both")<<'\n';
 }
 for(string mode:{"both","first","second","Ponly","update"}){
  if(!test(z,mode,true))continue;
  for(int direction:{1,-1})for(int end:{138,int(masks.size())-1}){
   Schedule h;
   for(auto ev:z)if(ev.first<=end)h.push_back(ev);
   if(end==138&&!test(h,mode,true))continue;
   for(int stage=0;stage<2;stage++){
    for(int j=0;j<(int)h.size();){
      int erase=direction>0?j:int(h.size())-1-j;
      Schedule v=h;v.erase(v.begin()+erase);
      if(test(v,mode))h=std::move(v);else j++;
    }
   }
   test(h,mode,true);
  }
 }
}
void extra(Plan plan){
 vector<B> masks;
 Graph g,base,shadow;
 B selected=0;Stats st;
 for(int t=0;t<int(tape.size())+128;t++){
  R i=t<int(tape.size())?tape[t]:R{};
  B mask=plan.selected(t,1,0);
  selected|=mask;
  if(t>=91){
   hist<<plan.x<<','<<plan.z<<','<<t;
   for(int k:{3,4,5,6}){
    B b=bit(k);
    hist<<','<<(!(g.g[0]&b)?'-':(g.longer[0]&b)?((g.derived[0]&b)?'C':'L'):((g.derived[0]&b)?'D':'O'));
   }
   hist<<','<<(mask>>3)<<','<<((selected&~g.g[0])>>3)<<'\n';
  }
  masks.push_back(selected&~g.g[0]);
  tick(shadow,i,selected&~g.g[0],"both",st);
  step52(base,n,i,arm);
  g.derived[0]|=mask;
  auto d=step52(g,n,i,arm);
  assert(!(mask&~d.demote[0]));
 }
 minimum53(plan,masks);
 for(auto control:{"protected","absentWindows","demoted"}){
  Graph h=string(control)=="protected"?base:string(control)=="demoted"?g:shadow;
  for(int op=0;op<5;op++){
   Graph r=h;
   if(op==1||op==2){
    EACH(k,S){
     if(op==1){
      r.g[0]|=bit(k);r.longer[0]|=bit(k);r.derived[0]&=~bit(k);r.life[0][k]=32;
     }else{
      r.g[0]&=~bit(k);r.longer[0]&=~bit(k);r.derived[0]&=~bit(k);r.life[0][k]=0;r.f[0]&=~bit(k);
     }
    }
   }
   int clean=1;string masks;
   for(B bg:{32,64})for(B u:{0,2,4}){
    Graph q=r;Stats local;
    tick(q,edges(0,bg|u,false),op==3||op==4?(q.g[0]&S):0,"both",local);
    B p;
    if(op==4)p=enumerate53(q,S,S,local).p[0]&S;
    else p=q.infer(law)[0]&S;
    if(u)clean&=p==u*4;
    masks+=to_string(p>>3)+";";
   }
   rev<<plan.x<<','<<plan.z<<','<<control<<','<<op<<','<<((h.g[0]&S)>>3)<<','<<((h.f[0]&S)>>3)<<','<<masks<<','<<clean<<'\n';
  }
 }
}
}
int main(){
 span53<<"x,z,end,window,num,strict\n";
 search53<<"x,z,mode,num,first,second,lostP,deltaUp,deltaDown,masks,strict,fixed,schedule\n";
 hist<<"x,z,t,edgeX,edgeY,edgeZ,edgeW,drop,missing\n";rev<<"x,z,control,op,G,F,masks,clean\n";
 B prev=0;
 for(B v:scene53.tape()){tape.push_back(edges(prev,v,false));prev=v;}
 out<<"x,z,mode,len,shift,targets,isL,first,second,lostP,deltaUp,deltaDown,stateDiff,masks,clean,start,period,passPhases\n";
 for(int x:{91,92})for(int z:{118,119}){
  Plan p{x,z};
  extra(p);run(p,"sham");run(p,"drop");
  for(string m:{"both","first","second","output","Ponly","update"}){
   for(int len:{1,2,4,8})run(p,m,len);
   for(int offset=1;offset<=8;offset++)run(p,m,1,offset);
  }
 }
}
#endif
