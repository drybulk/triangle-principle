#include <chrono>
#include "graph.cpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
using namespace std;
const string arms[]={"pin","cueConfirm","missConfirm","absentConfirm"};
struct Count{
 long up=0,down=0,conf=0,inactive=0,ap=0,an=0,sp=0,sn=0,fp=0,fn=0,nonTie=0,changed=0,awake=0,bendIn=0,bendOut=0,first=0,unique=0;
 long positiveOnly=0,negativeOnly=0,both=0;
 void add(int *r,int tick,int tie,bool alert,B x,const Graph &g){
  up+=r[4];down+=r[5];conf+=r[6];inactive+=!(r[4]||r[5]);
  ap+=!!(x&32);an+=!!(x&64);sp+=!!r[1];sn+=!!r[2];fp+=r[1]==15;fn+=r[2]==15;
  nonTie+=r[3]<4;unique+=r[3]==1;
  if(r[0]!=tie+1){
    if(!first)first=tick;
    changed++;awake+=alert;bendIn+=r[0]==4;bendOut+=tie==3;
    positiveOnly+=r[1]&&!r[2];negativeOnly+=!r[1]&&r[2];both+=r[1]&&r[2];
  }
 }
 void dump(ostream&o){o<<','<<up<<','<<down<<','<<conf<<','<<inactive<<','<<ap<<','<<an<<','<<sp<<','<<sn<<','<<fp<<','<<fn<<','<<nonTie<<','<<unique<<','<<changed<<','<<awake<<','<<bendIn<<','<<bendOut<<','<<first<<','<<positiveOnly<<','<<negativeOnly<<','<<both<<'\n';}
};
int main(int argc,char**argv){
 int end=argc>1?stoi(argv[1]):36000; string dest=argc>2?string("raw/")+argv[2]+".":"";
 ofstream o(argc==2?"/tmp/test54.csv":dest+"audit.csv"),off(argc==2?"/tmp/off54.csv":dest+"off.csv");
 o<<"arm,signal,seed,ticks,up,down,confirm,noUpDown,sigPlus,sigMinus,anyPlus,anyMinus,allPlus,allMinus,nonTie,unique,changed,awakeChanged,bendIn,bendOut,first1,posOnly,negOnly,both\n";
 off<<"arm,seed,t,G,F,C,L,ns\n";
 for(int enabled:{0,1})for(int seed:{3,4,5})for(auto arm:arms){
    string prefix=(enabled?arm:"random")+"-"+to_string(seed);
    if(argc>2&&prefix!=argv[2])continue;
    ifstream f("raw/"+prefix+".csv");string line;
    assert(getline(f,line));Graph actual,pin,cue,u,d;Count cnt;
    uint32_t rng=54;
    for(int t=1;t<=end;t++){
       assert(getline(f,line));stringstream s(line);string v[28];
       for(auto& a:v)assert(getline(s,a,','));
       assert(stoi(v[0])==t-1);
       B mask=stoull(v[14]);int tie=stoi(v[15]);rng=1664525*rng+1013904223;
       assert(tie==int(rng>>30));
       assert((mask&96)==(stod(v[13])>0?32:stod(v[13])<0?64:0));
       if(!enabled)mask&=~B(96);
       int r[11]{};
       auto start=chrono::steady_clock::now();
       decide(&actual,arm.c_str(),mask,tie,0,r);
       auto ns=chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now()-start).count();
       assert(r[0]==stoi(v[16]));
       if(enabled){for(int j=1;j<11;j++)assert(r[j]==stoi(v[16+j]));}
       else{
         assert(!r[1]&&!r[2]&&r[3]==4&&r[0]==tie+1);
         off<<arm<<','<<seed<<','<<t<<','<<r[7]<<','<<r[8]<<','<<r[9]<<','<<r[10]<<','<<ns<<'\n';
       }
       cnt.add(r,t,tie,v[1].empty(),mask,actual);
       int r1[11]{},r2[11]{},r3[11]{},r4[11]{};
       decide(&pin,"pin",mask,tie,0,r1);
       decide(&cue,"cueConfirm",mask,tie,0,r2);
       decide(&u,arm.c_str(),mask,tie,1,r3);
       decide(&d,arm.c_str(),mask,tie,2,r4);
       assert(!memcmp(&u,&pin,sizeof u)&&equal(r1,r1+11,r3));
       if(arm!="pin")assert(!memcmp(&d,&cue,sizeof d)&&equal(r2,r2+11,r4));
       if(t==12000||t==end){
         o<<arm<<','<<(enabled?"ON":"OFF")<<','<<seed<<','<<t;cnt.dump(o);o.flush();
       }
    }
 }
}
