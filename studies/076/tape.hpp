struct Tape{
 int v[64];
 Tape(int seed){mt19937 rng(45100+seed);
  for(int t=0;t<64;t+=4){
   iota(v+t,v+t+4,0);for(int j=3;j>0;j--)swap(v[t+j],v[t+rng()%(j+1)]);
  }
 }
};
