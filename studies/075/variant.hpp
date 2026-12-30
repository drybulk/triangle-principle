struct Variant: Graph{
 template<class Observe=Null> void tick(int h,int n,int L,const bool q[],int r,Observe record={}){
  Graph::tick(h,n,L,q,r==1||r==2||r==4,r==2,r>=3,r!=5,record);
 }
};
