struct Variant: Graph {
 template<class Observe=Null> void tick(int h,int n,int L,const bool q[],int r,Observe record={}){
  Graph::tick(h,n,L,q,r%10==4,false,true,true,r>=10,record);
 }
};
