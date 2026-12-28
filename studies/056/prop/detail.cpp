#define PROP_LIBRARY
#include "paired.cpp"
int main(){
 cout<<"seed,t,lag,removed,aSigStored,aSigActive,aSigC,plus,minus,chosen,ties,chosenNoC,plusNoC,minusNoC\n";
 for(int seed:{3,4}){
    string arm="missConfirm";
    ifstream in("../../054/tier/raw/"+arm+"-"+to_string(seed)+".csv");string line;getline(in,line);
    Graph g;
    map<pair<int,int>,Graph> branches;
    ifstream rows("observed.csv");getline(rows,line);
    map<int,int> end,prev;
    while(getline(rows,line)){
       stringstream ss(line);string v[14];for(auto&x:v)assert(getline(ss,x,','));
       if(v[0]==arm&&stoi(v[1])==seed&&stoi(v[3])==2&&stoi(v[13])>0){
          end[stoi(v[2])]=stoi(v[13]);prev[stoi(v[2])]=stoi(v[4]);
       }
    }
    map<int,int> vis,rem;
    ifstream pairs("../../055/vision/audit.csv");getline(pairs,line);
    while(getline(pairs,line)){
       stringstream ss(line);string v[24];for(auto&x:v)assert(getline(ss,x,','));
       if(v[0]==arm&&stoi(v[1])==seed){vis[stoi(v[2])]=stoi(v[16]);rem[stoi(v[2])]=stoi(v[23]);}
    }
    for(int t=0;t<=end.rbegin()->first+20;t++){
       assert(getline(in,line));stringstream ss(line);string v[17];for(auto&x:v)assert(getline(ss,x,','));
       B x=stoull(v[14]),a=bit(stoi(v[16]));int tie=stoi(v[15]);
       if(end.count(t))for(int k:{0,1})branches[{t,k}]=g;
       stepBoth56(g,N,pulse(x),arm);stepBoth56(g,N,pulse(a),arm);
       for(auto&[key,h]:branches){
          auto [start,k]=key;
          int lag=t-start;
          if(lag>end.at(start))continue;
          B y=lag?x:(x&(bit(31)-1))|bits(k?rem[t]:vis[t],prev[t]);
          stepBoth56(h,N,pulse(y),arm);
          Graph no=h;int stored=0,active=0,C=0;
          for(int j=1;j<=4;j++){
             stored|=((h.g[j]&signs)>>5)<<(2*(j-1));
             active|=((h.f[j]&signs)>>5)<<(2*(j-1));
             C|=((h.longer[j]&signs)>>5)<<(2*(j-1));
             no.g[j]&=~(h.longer[j]&signs);
          }
          auto before=query(h,tie,0),after=query(no,tie,0);
          cout<<seed<<','<<start<<','<<lag<<','<<k<<','<<stored<<','<<active<<','<<C<<','<<before.plus<<','<<before.minus<<','<<before.chosen<<','<<before.ties<<','<<after.chosen<<','<<after.plus<<','<<after.minus<<'\n';
          stepBoth56(h,N,pulse(a),arm);
       }
    }
 }
}
