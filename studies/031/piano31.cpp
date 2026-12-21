// Reconstruct the shared state of the real performance with the preceding engine.
#define main old_study30
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#include "../030/piano30.cpp"
#pragma GCC diagnostic pop
#undef main

constexpr int T=1450,L=N+5,M=L*L;
using Set=bitset<M>;
using Tri=array<Bits,M>;
Set plain;
int midi(int p){int j=find(pitch,pitch+N,p)-pitch;assert(j<N);return j;}
int idx(int old){return old/N*L+old%N;}
struct Replay{
  array<int,M> expiry{},nq{};
  array<Set,D> queue{};
  Set g,f,born;
  Tri w{},cross{};
  long long due_total=0,due_read=0,due_links=0,read_links=0,w0=0,wmix=0,whigher=0,add=0,tail=0,addu=0;
  int size=0,peak=0,last=-1,peakg=0,first_read=-1;
  Set links;
  void write(int e,int t){
    expiry[e]=t+K;
    assert(!queue[t%D][e]);
    queue[t%D].set(e);nq[e]++;size++;
    g.set(e);f.set(e);
  }
  Replay(const Model& r,bool connect,int route){
    for(int j=0;j<E;j++){
       int e=idx(j);
       expiry[e]=r.expiry[j];nq[e]=r.pending[j];size+=nq[e];
       g[e]=r.stored[j];f[e]=r.active[j];
       for(int i=0;i<D;i++)queue[i][e]=r.alarms[i][j];
    }
    int x=midi(49),z=midi(78),h=N+4;
    if(connect)write(h*L+z,T);
    for(int i=0;i<2;i++){
        int y=midi(i?77:61),a=N+2*i,b=a+1;
        if(connect){write(x*L+a,T);write(y*L+b,T);}
        if(route&(1<<i))for(int j:{a,b}){links.set(j*L+h);write(j*L+h,T);}
    }
    peak=size;peakg=g.count();
  }
  void step(int t,const Set& ext,int last_input,int omit=-1,vector<int>* probes=nullptr){
    Set due=queue[t%D],used,prop;
    queue[t%D].reset();
    w.fill(0);cross.fill(0);born.reset();
    array<Bits,L> outgoing{},incoming{};
    for(int e=0;e<M;e++)if(g[e]&&!f[e]){
       int i=e/L,j=e%L;
       outgoing[i]|=bit(j);incoming[j]|=bit(i);
    }
    auto third=[&](int a,int b,int c){
       int left=a*L+b,right=b*L+c;
       int id=left*L+c;
       if(probes && a>=N && b>=N && c>=N)probes->push_back(id);
       // A single proposal can be omitted by the audit, without altering use.
       if(id!=omit)prop.set(a*L+c);
       used.set(left);used.set(right);
       if(a<N&&b<N&&c<N){w[left]|=bit(c);w0++;}
       else if(a<N||b<N||c<N){cross[left]|=bit(c);wmix++;}
       else whigher++;
    };
    for(int e=0;e<M;e++)if(due[e]){
       int a=e/L,b=e%L;
       for(Bits m=outgoing[b]&~bit(a);m;m&=m-1)third(a,b,__builtin_ctzll(m));
       for(Bits m=incoming[a]&~bit(b);m;m&=m-1)third(__builtin_ctzll(m),a,b);
    }
    due_total+=due.count();due_read+=(due&used).count();
    due_links+=(due&links).count();read_links+=(due&used&links).count();
    if(first_read<0&&(used&links).any())first_read=t;
    Set refresh=(prop&~used)|ext;
    born=refresh&~ext&~g&plain;
    add+=born.count();addu+=(refresh&~ext&~g&~plain).count();
    if(born.any())last=t;
    if(t>last_input)tail+=born.count();
    for(int e=0;e<M;e++){
       if(due[e]){--size;f[e]=--nq[e]>0;}
       if(refresh[e])write(e,t);
       else if(g[e]&&expiry[e]==t){assert(!nq[e]);g.reset(e);}
    }
    peak=max(peak,size);peakg=max(peakg,int(g.count()));
  }
};
struct Diff{
 int first[5]={-1,-1,-1,-1,-1},ticks[5]={};
 void inspect(const Replay& a,const Replay& b,int t){
   bool changed[]={a.cross!=b.cross,a.w!=b.w,((a.f^b.f)&plain).any(),((a.g^b.g)&plain).any(),a.born!=b.born};
   for(int i=0;i<5;i++)if(changed[i]){
     if(first[i]<0)first[i]=t;
     ticks[i]++;
   }
 }
};
string node(int i){
 if(i<N)return to_string(pitch[i]);
 return vector<string>{"[49:61]","[61:78]","[49:77]","[77:78]","[49:78]"}[i-N];
}
int dual(int a){
 if(a==midi(61))return midi(77);
 if(a==midi(77))return midi(61);
 if(a>=N&&a<N+4)return N+((a-N)^2);
 return a;
}
// Complete dynamic state match. Off-graph expiry cells have no semantic effect.
bool mirror(const Replay& a,const Replay& b){
 for(int e=0;e<M;e++){
    int r=dual(e/L)*L+dual(e%L);
    if(a.g[e]!=b.g[r]||a.f[e]!=b.f[r])return false;
    if(a.g[e]&&a.expiry[e]!=b.expiry[r])return false;
    if(a.f[e])for(int d=0;d<D;d++)if(a.queue[d][e]!=b.queue[d][r])return false;
 }
 return true;
}
void higher(const Model& state,int variant){
  ofstream log(variant==1?"higher.csv":"higher_xy.csv");
  ofstream trace(variant==1?"return.csv":"return_xy.csv");
  trace<<"omit,t,kind,a,b,c,original\n";
  log<<"omit_tick,a,b,c,stored_new,changed_refresh,first_mixed,first_W,first_F,first_G,first_new,base_births,without_births\n";
  Replay x(state,true,variant);
  int end=T+3*768;
  for(int t=T+1;t<=end;t++){
    auto before=x;vector<int> probes;
    x.step(t,{},T,-1,&probes);
    for(int id:probes){
      auto y=before;y.step(t,{},T,id);
      int a=id/(L*L),b=id/L%L,c=id%L,e=a*L+c;
      bool changed=x.queue[t%D]!=y.queue[t%D];
      assert((x.queue[t%D]^y.queue[t%D]).count()==int(changed));
      Diff diff;auto z=x;
      if(changed){
        assert(x.queue[t%D][e]&&!y.queue[t%D][e]);
        for(int j=t+1;j<=end;j++){
          z.step(j,{},T);y.step(j,{},T);diff.inspect(z,y,j);
          auto report=[&](int kind,int e,int c,bool base){
             trace<<t<<","<<j<<","<<kind<<","<<node(e/L)<<","<<node(e%L)<<",";
             if(c>=0)trace<<node(c);
             trace<<","<<base<<"\n";
          };
          for(int kind=0;kind<5;kind++)if(diff.first[kind]==j){
             if(kind<2){
               const auto &g=kind?z.w:z.cross,&h=kind?y.w:y.cross;
               for(int i=0;i<M;i++)for(Bits u=g[i]^h[i];u;u&=u-1){
                 int c=__builtin_ctzll(u);
                 report(kind,i,c,g[i]&bit(c));
               }
             }else{
               auto g=kind==2?z.f:kind==3?z.g:z.born,h=kind==2?y.f:kind==3?y.g:y.born;
               for(int i=0;i<M;i++)if(plain[i]&&g[i]!=h[i])report(kind,i,-1,g[i]);
             }
          }
        }
      }
      log<<t<<","<<node(a)<<","<<node(b)<<","<<node(c)<<","<<(changed&&!before.g[e])<<","<<changed;
      for(int v:diff.first)log<<","<<v;
      if(changed)log<<","<<z.add<<","<<y.add;else log<<",,";
      log<<"\n";
    }
  }
}
// Scan every pure proposal during continued input. Follow the first novel
// ones which actually lose a new relation on single-proposal ablation.
void novel(const Model& state){
 ofstream report("novel.csv"),cases("novel_forks.csv");
 report<<"route,pure,novel_proposals,sole_births,followed\n";
 cases<<"route,t,a,b,c,previously_seen,continue,until,mixed,W,F,G,birth\n";
 for(int route:{1,3}){
   Replay x(state,true,route);Set ever=x.g;
   int all=0,births=0,sole=0,followed=0;
   for(int t=T+1;t<=stop;t++){
     Set ext;
     for(int j=0;j<E;j++)if(obs[t][j])ext.set(idx(j));
     auto before=x;vector<int> probes;
     x.step(t,ext,stop-2304,-1,&probes);
     for(int id:probes){
       ++all;
       int a=id/(L*L),b=id/L%L,c=id%L,e=a*L+c;
       if(before.g[e]||!x.g[e])continue;
       ++births;
       auto y=before;y.step(t,ext,stop-2304,id);
       if(y.g[e])continue;
       ++sole;
       if(followed>=8)continue;
       ++followed;
       assert((x.g^y.g).count()==1 && (x.f^y.f).count()==1);
       for(bool live:{false,true}){
       Diff d;auto z=x,other=y;
       int until=min(stop,t+2304);
       for(int j=t+1;j<=until;j++){
          Set next;
          for(int k=0;k<E;k++)if(live&&obs[j][k])next.set(idx(k));
          z.step(j,next,stop-2304);other.step(j,next,stop-2304);d.inspect(z,other,j);
          if(j==d.first[4])for(int e=0;e<M;e++)if(z.born[e]!=other.born[e])
            cerr<<t<<" live="<<live<<" at "<<j<<" "<<node(e/L)<<" -> "<<node(e%L)<<" original="<<z.born[e]<<endl;
       }
       cases<<route<<","<<t<<","<<node(a)<<","<<node(b)<<","<<node(c)<<","<<ever[e]<<","<<live<<","<<until;
       for(int v:d.first)cases<<","<<v;
       cases<<endl;
       }
     }
     ever|=x.g;
   }
   report<<route<<","<<all<<","<<births<<","<<sole<<","<<followed<<endl;
 }
}
int main(){
 cin>>stop;obs.resize(stop+1);for(int& p:pitch)cin>>p;
 for(int j=0;j<E;j++)plain.set(idx(j));
 int t,e;while(cin>>t>>e)obs[t].set(e);
 Model state(1);
 for(int t=1;t<=T;t++)state.tick(t);
 int edge=midi(49)*N+midi(78);
 assert(state.born[edge]&&state.full[edge]==(bit(midi(61))|bit(midi(77))));
 higher(state,1);higher(state,3);novel(state);
 ofstream totals("piano31.csv"),pairs("piano31_pairs.csv"),prior("piano31_prior.csv");
 totals<<"input,variant,end,new_base,new_aux,tail_base,last_new,base_W,mixed_W,aux_W,due,read_due,link_due,read_link_due,first_link_use,peak_q,peak_g,end_base_g,end_base_f,end_g,end_f\n";
 pairs<<"input,left,right,first_mixed,first_W,first_F,first_G,first_new,mixed_ticks,W_ticks,F_ticks,G_ticks,new_ticks\n";
 prior<<"input,end,first_W,first_F,first_G,first_new\n";
 ofstream probe("piano31_probe.csv");
 probe<<"tick,kind,a,b,c,X,Y\n";
 for(bool live:{false,true}){
   Model flat=state;
   flat.kind=0;flat.via.fill(-1);flat.full.fill(0);
   int last_input=live?stop-3*768:T,until=last_input+3*768;
   string label=live?"continue":"cut";
   Model a=state,b=state;
   a.via[edge]=midi(61);b.via[edge]=midi(77);
   a.full[edge]=bit(a.via[edge]);b.full[edge]=bit(b.via[edge]);
   Pair diff;
   for(int t=T+1;t<=T+3*768;t++){
      Flags saved=obs[t];if(!live)obs[t].reset();
      a.tick(t);b.tick(t);diff.compare(a,b,t);obs[t]=saved;
   }
   prior<<label<<","<<T+3*768<<","<<diff.first_w<<","<<diff.first_f<<","<<diff.first_g<<","<<diff.first_new<<endl;
   if(live)assert(diff.first_w==1624&&diff.first_f==1624&&diff.first_g==1775&&diff.first_new==1819);
   vector<string> names={"flat","detached","access","X","Y","XY"};
   vector<Replay> runs;
   for(int i=0;i<6;i++)runs.emplace_back(state,i>=2,i==1?3:max(0,i-2));
   Diff d[6][6];
   assert(mirror(runs[3],runs[4]));
   if(!live){
      ofstream trial("piano31_symmetry.csv");
      trial<<"last_input,end,mirror_lost,X_births,Y_births,first_count_W,first_count_G,first_count_birth\n";
      for(int end_input:{T,1558,1574}){
         Replay x=runs[3],y=runs[4];
         int lost=-1,w=-1,g=-1,b=-1;
         for(int k=T+1;k<=end_input+2304;k++){
            Set ex;
            if(k<=end_input)for(int j=0;j<E;j++)if(obs[k][j])ex[idx(j)]=true;
            x.step(k,ex,end_input);y.step(k,ex,end_input);
            if(lost<0&&!mirror(x,y))lost=k;
            if(w<0&&x.w0!=y.w0)w=k;
            if(g<0&&(x.g&plain).count()!=(y.g&plain).count())g=k;
            if(b<0&&x.born.count()!=y.born.count())b=k;
         }
         trial<<end_input<<','<<end_input+2304<<','<<lost<<','<<x.add<<','<<y.add<<','<<w<<','<<g<<','<<b<<endl;
         assert(lost==(end_input==1574?1574:-1));
      }
   }
   for(int t=T+1;t<=until;t++){
     Set ext;
     if(live&&obs[t].any())for(int j=0;j<E;j++)if(obs[t][j])ext.set(idx(j));
     for(auto &r:runs)r.step(t,ext,last_input);

     if(t<=T+2304){
       Flags saved=obs[t];if(!live)obs[t].reset();
       flat.tick(t);obs[t]=saved;
       for(int j=0;j<E;j++){
          int h=idx(j);
          assert(runs[0].g[h]==flat.stored[j]&&runs[0].f[h]==flat.active[j]&&runs[0].w[h]==flat.witnesses[j]);
       }
     }
     if(!live&&t<=2122){
       auto& u=runs[3];auto& v=runs[4];
       auto report=[&](const string& label,Set a,Set b){
          for(int j=0;j<M;j++)if((a[j]!=b[j])&&plain[j])
             probe<<t<<','<<label<<','<<node(j/L)<<','<<node(j%L)<<",,"<<a[j]<<','<<b[j]<<'\n';
       };
       if(t==1816)report("F",u.f,v.f);
       if(t==2104)report("G",u.g,v.g);
       if(t==2122)report("birth",u.born,v.born);
       if(t==1642||t==1816||t==1834){
          auto &a=t==1834?u.w:u.cross;
          auto &b=t==1834?v.w:v.cross;
          for(int j=0;j<M;j++)for(Bits m=a[j]^b[j];m;m&=m-1){
             int k=__builtin_ctzll(m);
             probe<<t<<','<<(t==1834?"W":"mixed")<<','<<node(j/L)<<','<<node(j%L)<<','<<node(k)<<','<<bool(a[j]&bit(k))<<','<<bool(b[j]&bit(k))<<'\n';
          }
       }
     }
     for(int j=1;j<6;j++)for(int i=0;i<j;i++)d[i][j].inspect(runs[i],runs[j],t);
     auto& f=runs[0];auto& s=runs[1];assert(((f.g^s.g)&plain).none()&&((f.f^s.f)&plain).none()&&f.w==s.w);
   }

   assert(d[3][4].first[0]==1642&&d[3][4].first[1]==1834&&d[3][4].first[2]==1816);
   assert(d[3][4].first[3]==(live?1912:2104)&&d[3][4].first[4]==(live?1912:2122));
   for(int j=0;j<6;j++){
      auto &r=runs[j];
      totals<<label<<','<<names[j]<<','<<until<<','<<r.add<<','<<r.addu<<','<<r.tail<<','<<r.last<<','<<r.w0<<','<<r.wmix<<','<<r.whigher<<','<<r.due_total<<','<<r.due_read<<','<<r.due_links<<','<<r.read_links<<','<<r.first_read<<','<<r.peak<<','<<r.peakg<<','<<(r.g&plain).count()<<','<<(r.f&plain).count()<<','<<r.g.count()<<','<<r.f.count()<<endl;
      for(int i=0;i<j;i++){
        pairs<<label<<','<<names[i]<<','<<names[j];
        for(int k:d[i][j].first)pairs<<','<<k;
        for(int k:d[i][j].ticks)pairs<<','<<k;
        pairs<<endl;
      }
   }
 }
}
