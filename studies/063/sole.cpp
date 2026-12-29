#include "../061/audit.hpp"
bool test(Graph g,int m,const string&prefix){
 if(via(g,0,5)!=(16|128))return false;
 for(int b:{4,7})if(!(g.f[0]&bit(b))||!(g.derived[b]&~g.longer[b]&~g.f[b]&32))return false;
 for(int cut:{0,4,7}){
    auto h=g;
    if(cut)h.f[cut]|=32;
    auto d=step60(h,39,pulse(32),"absentConfirm",m);
    for(int b:{4,7}){
        bool expect=cut&&cut!=b;
        assert(bool(d.promote[b]&32)==expect);
        assert(bool(h.derived[b]&h.longer[b]&32)==expect);
    }
    assert(h.g[0]&32);
    cout<<m<<','<<prefix<<','<<cut<<','<<!!(d.promote[4]&32)<<','<<!!(d.promote[7]&32)<<'\n';
 }
 return true;
}
bool search(Graph g,int m,int n,string s){
 if(!n)return test(g,m,s);
 for(int x:{0,16,32,128,160}){if(s.empty()&&(x&32))continue;if((n%2==1)!=(x==16))continue;
    auto h=g;stepG(h,x,m);
    if(search(h,m,n-1,s+" "+to_string(x)))return true;
 }
 return false;
}
int main(){
 cout<<"mode,prefix,blocked,promote4,promote7\n";
 for(int m:{6,7}){
    bool found=false;
    for(int n=2;n<=14&&!found;n+=2)found=search({},m,n,"");
    assert(found);
 }
}
