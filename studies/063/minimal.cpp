#include "../061/audit.hpp"
#include "../060/graph.cpp"
bool same(const Graph&a,const Graph&b){return !memcmp(&a,&b,sizeof a);}
void merge(int m){
 Graph h[2],pre[2];int tag[2];
 for(int row:{0,1}){
    vector<int> actions=m==7?vector<int>{1,4,1,4,4,4,1,row?4:1,4,1}:vector<int>{1,1,4,4,4,4,4,4};
    vector<int> masks=m==7?vector<int>{0,0,0,0,0,32,0,0,row?32:0,32,0}:vector<int>{128,128,0,32,128,128,row?160:128,0,160};
    auto &g=h[row];int t=actions.size();
    for(int i=0;i<t;i++){
        assert(!(masks[i]&32)||(i&&actions[i-1]==4));
        stepG(g,masks[i],m);stepG(g,bit(actions[i]),m);
    }
    auto full=g;int stats[21]{};
    decide(&full,"absentConfirm",masks.back(),3,m,stats,-1);
    stepG(g,masks.back(),m);
    assert(has(g));pre[row]=g;
    auto v=vote(g,3),u=vote(g,3,true);
    assert(v.pick==4&&stats[0]==v.pick&&(stats[19]?stats[19]:stats[0])==u.pick);
    if(m==7) assert(row?(!v.plus&&!u.plus):(u.plus==1));
    tag[row]=!openC(g)?0:u.pick==4?1:2;
    cout<<m<<','<<row<<','<<t<<','<<tag[row]<<','<<v.plus<<','<<v.pick<<','<<u.pick<<','<<via(g,4,5)<<'\n';
    stepG(g,16,m);assert(same(g,full));
 }
 assert(tag[0]==2&&tag[1]==0&&!same(pre[0],pre[1])&&same(h[0],h[1]));
 for(int x:{0,32,64,128}){
    Graph a=h[0],b=h[1];stepG(a,x,m);stepG(b,x,m);assert(same(a,b));
 }
}
int main(){
 cout<<"mode,branch,t,label,plus,pick,masked,via45\n";
 merge(7);merge(6);
}
