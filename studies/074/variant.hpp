// Evaluator switches only. Each row selects a fixed law.
struct Variant:Graph {
 void tick(int h,int n,int L,const bool q[],int r){
  Graph::tick(h,n,L,q,r==1||r==3||r==5||r>=7,r==2||r==3||r>=6,r>=4,r!=8);
 }
};
