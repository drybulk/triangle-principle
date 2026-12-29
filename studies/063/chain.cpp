#include "../061/audit.hpp"
char state(const Graph&g,int a,int b){
 if(!(g.g[a]&bit(b)))return '-';
 return "ODLC"[bool(g.derived[a]&bit(b))+2*bool(g.longer[a]&bit(b))];
}
void removeEdge(Graph &g,int s){
 for(auto row:{&Graph::g,&Graph::f,&Graph::derived,&Graph::longer})(g.*row)[s]&=~bit(4);
 g.life[s][4]=0;
}
int main(){
 ofstream isolated("chain_paths.csv");
 isolated<<"tape,t,stage,s,postSignalLag,pre45,pivots,writeDelta,firstVoteDelta,firstChoiceDelta,original,altered,tie,plus,minus,altPlus,altMinus\n";
 string tape;
 int s,t;
 cout<<"tape,s,signal,t,stage,mask,beforeS4,afterS4,life,pre45,post45,F0s,Fs4,F45,W0s4,W0s4Count,Ws45,Ws45Count,up,down,choice,cutPick,removePick,cutVotes,removeVotes,cut45,remove45,cutS5,removeS5,demoteSource\n";
 while(cin>>tape>>s>>t){
    auto xs=load("../061/raw/"+tape+".csv");
    int m=tape[1]-'0';string arm=tape.find("miss")!=string::npos?"missConfirm":"absentConfirm";
    Graph g,cut,del;
    bool used=false;
    assert((int)xs.size()>t+16);
    for(int j=0;j<=t+16;j++){
      for(int a:{0,1}){
        B x=a?bit(xs[j].a):xs[j].x;
        auto pre=g;auto d=step60(g,39,pulse(x),arm,m);
        if(!a)assert(vote(g,xs[j].tie0).pick==xs[j].a);
        if(j<t-5)continue;
        bool up=d.promote[s]&16,down=d.demote[s]&16;
        bool fire=up && j>=t-4 && j<t;
        if(used){
            stepG(cut,x,m,arm);stepG(del,x,m,arm);
        }else{cut=g;del=g;}
        if(fire){
            assert(!used&&a&&x==16&&state(pre,s,4)=='D'&&state(g,s,4)=='C'&&!(pre.f[s]&16));
            // Restore just the unpromoted D, retaining the ordinary countdown.
            // The command pulse does not directly touch s, so contact suppression is unchanged.
            cut.longer[s]&=~B(16);
            cut.life[s][4]=pre.life[s][4]-1;
            if(!cut.life[s][4])removeEdge(cut,s);
            removeEdge(del,s);used=true;
        }
        if(j==t&&!a)assert(used&&state(g,s,4)=='C'&&(x&32));
        Vote v=vote(g,xs[j].tie0),w=vote(cut,xs[j].tie0),z=vote(del,xs[j].tie0);
        if(!used)assert(!memcmp(&cut,&g,sizeof g)&&!memcmp(&del,&g,sizeof g)&&v==w&&v==z);
        auto changed=[&](const Graph&r,int u,int b){
            return state(g,u,b)!=state(r,u,b)||((g.f[u]^r.f[u])&bit(b));
        };
        B src=0;
        if(down){
            auto i=pulse(x);
            for(int u=0;u<39;u++)if(i[u]&&u!=4&&(pre.g[u]&bit(s))){
                if(arm=="missConfirm"?(pre.f[u]&bit(s))&&!(pre.f[s]&16)&&!(i[u]&16):!(pre.f[u]&bit(s))&&(i[u]&16))src|=bit(u);
            }
            assert(src);
        }
        B p=via(pre,0,4),q=via(pre,s,5);
        // Drop only this path's contribution to the s->5 write. Since this pair
        // is never in I, no external credit eligibility depends on its pivot count.
        if(state(pre,s,4)=='C'&&(q&16)){
            auto h=g,base=g;
            if(q==16){
               h.f[s]&=~B(32);
               if(!(pre.g[s]&32)){
                 h.g[s]&=~B(32);h.derived[s]&=~B(32);h.longer[s]&=~B(32);h.life[s][5]=0;
               }
            }
            int delta=memcmp(&h,&g,sizeof g)!=0;
            if(m==6&&j==t&&!a){auto ref=g;ref.f[s]^=32;assert(state(pre,s,5)=='D'&&state(g,s,5)=='D'&&!memcmp(&h,&ref,sizeof h));}
            int firstV=-1,firstA=-1,original=0,altered=0,tie=0,aP=0,aM=0,bP=0,bM=0;
            for(int l=2*j+a;l<=2*(t+16);l++){
               auto [sMask,action,tie0]=xs[l/2];
               if(l!=2*j+a){
                   B obs=(l%2)?bit(action):sMask;
                   stepG(base,obs,m,arm);stepG(h,obs,m,arm);
               }
               if(l%2)continue;
               auto va=vote(base,tie0),vb=vote(h,tie0);
               assert(va.pick==action);
               if(!(va==vb)&&firstV<0)firstV=l/2;
               if(va.pick!=vb.pick){firstA=l/2;original=va.pick;altered=vb.pick;tie=tie0+1;aP=va.plus;aM=va.minus;bP=vb.plus;bM=vb.minus;break;}
            }
            isolated<<tape<<','<<j<<','<<(a?"A":"S")<<','<<s<<','<<j-t<<','<<state(pre,4,5)<<','<<pc(q)<<','<<delta<<','<<firstV<<','<<firstA<<','<<original<<','<<altered<<','<<tie<<','<<aP<<','<<aM<<','<<bP<<','<<bM<<'\n';
        }
        cout<<tape<<','<<s<<','<<t<<','<<j<<','<<(a?"A":"S")<<','<<x<<','<<state(pre,s,4)<<','<<state(g,s,4)<<','<<int(g.life[s][4])<<','<<state(pre,4,5)<<','<<state(g,4,5)
            <<','<<!!(pre.f[0]&bit(s))<<','<<!!(pre.f[s]&16)<<','<<!!(pre.f[4]&32)<<','<<!!(p&bit(s))<<','<<pc(p)<<','<<!!(q&16)<<','<<pc(q)<<','<<up<<','<<down
            <<','<<(a?0:v.pick)<<','<<(a?0:w.pick)<<','<<(a?0:z.pick)<<','<<(!a&&!(v==w))<<','<<(!a&&!(v==z))<<','<<changed(cut,4,5)<<','<<changed(del,4,5)<<','<<changed(cut,s,5)<<','<<changed(del,s,5)<<','<<src<<'\n';
      }
    }
 }
}
