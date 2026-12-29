inline int outer=6;
Rows input(B x,bool bi){Rows i{};i[0]=x;return bi?pulses(x):i;}
Rows pairIn(int j,bool bi){return input(bit(1+j%2)|bit(3+j/2),bi);}
B cs(const G&g){B z=0;for(int m=outer;m<48;m++)if(g.longer[m]&32)z|=bit(m);return z;}
int identity(const G&g,int m){
 int r=0;for(int j=0;j<4;j++)if(g.g[1+j%2]&g.g[3+j/2]&bit(m))r|=1<<j;return r;
}
struct Tape{
 int v[64];
 Tape(int seed){mt19937 rng(45100+seed);
  for(int t=0;t<64;t+=4){
   iota(v+t,v+t+4,0);for(int j=3;j>0;j--)swap(v[t+j],v[t+rng()%(j+1)]);
  }
 }
};
B role(const G&g,int j){return g.g[3+j/2]&g.g[1+j%2]&g.g[0]&cs(g);}
int cmask(const G&g){int t=0;EACH(m,cs(g))t|=identity(g,m);return t;}
