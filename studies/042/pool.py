"""Fixed pool at first observation. Internal nodes are indices 0 and 1."""
from pathlib import Path
import csv,sys
from itertools import combinations_with_replacement
from multiprocessing import Pool
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play

def bits(x):
    while x:
        q=x&-x
        yield q.bit_length()-1
        x-=q

def state(h):
    g=list(h[0])
    for r in h[1:]:
        for i,a in enumerate(r):g[i]|=a
    return g,h[-1]
def step(h,o):
    g,f=state(h)
    v=list(o)
    for i,gi in enumerate(g):
        z=0
        for b in bits(f[i]):z|=g[b]^f[b]
        for b in bits(gi^f[i]):z|=f[b]
        v[i]|=z&~(1<<i)
    return h[1:]+[v]
def trim(h,mask):
    return [[0 if mask>>i&1 else a&~mask for i,a in enumerate(r)] for r in h]
def equal(h):
    return all(r[0]>>2==r[1]>>2 and (r[0]>>1&1)==(r[1]&1)
               and all((v&3) in [0,3] for v in r[2:]) for r in h)
def tri(h):
    g,f=state(h)
    return lambda a,b,c: a!=c and (g[a]>>b & g[b]>>c & (f[a]>>b ^ f[b]>>c) & 1)
def diff(h,z):
    g,f=state(h);u,v=state(z)
    for i in range(2,len(g)):
        for b in bits((g[i]|u[i])&~3):
            a=(g[b]^f[b] if f[i]>>b&1 else f[b]) if g[i]>>b&1 else 0
            d=(u[b]^v[b] if v[i]>>b&1 else v[b]) if u[i]>>b&1 else 0
            if (a^d)&~(3|1<<i):return True
    return False

def run(s):
    seq=s['seq'];notes=sorted(set(sum(seq,[]))-{'rest'})
    n=len(notes)+2;idx={a:i+2 for i,a in enumerate(notes)}
    O=[[0]*n];sites=[]
    for t,j,obs in play(s):
        u=[0]*n
        for a,b in obs:u[idx[a]]|=1<<idx[b]
        O.append(u)
        if j<3:continue
        a,b,c=seq[j-3:j]
        for x in sorted(set(b)-{'rest'}):
            I=[i for i,v in enumerate(b) if v==x]
            if len(I)!=2:continue
            l=[a[i] for i in I];r=[c[i] for i in I]
            if 'rest' in l+r or x in l+r or len(set(l))<2 or len(set(r))<2:continue
            sites.append((t,x,l,r))
    if not sites:return []
    O.extend([[0]*n]*4)
    t0=next(t for t,j,o in play(s) if o)
    ends=sorted(set(v for t,j,o in play(s) if t==t0 for e in o for v in e))
    out=[]
    for k in (4,8):
        for x,y in combinations_with_replacement(ends,2):
            seed=O[t0].copy()
            for m,a in enumerate([x,y]):seed[m]|=1<<idx[a];seed[idx[a]]|=1<<m
            h=[[0]*n]*k;prev=0
            for t,b,l,r in sites:
                for j in range(prev+1,t+1):
                    h=step(h,seed if j==t0 else O[j])
                    if x==y:assert equal(h)
                prev=t
                z=trim(h,3)
                assert not diff(h,z)
                row=dict(song=s['id'],tick=t,k=k,x=x,y=y,b=b,a=l[0],d=l[1],c=r[0],e=r[1],sym=int(x==y),distinct=int(len(set(l+r))==4),age=t-t0)
                L=list(map(idx.get,l));R=list(map(idx.get,r))
                g,f=state(h)
                row.update(twoWay=int(any(g[p]&~3 and any(v>>p&1 for v in g[2:]) for p in (0,1))),mOut=int(bool(g[0])),nOut=int(bool(g[1])),unequal=int(not equal(h)))
                w=tri(h)
                P=[{(i,j) for i in [0,1] for j in [0,1] if w(L[i],m,R[j])} for m in [0,1]]
                row.update(mediated=int(bool(P[0]|P[1])),different=int(P[0]!=P[1]),pair=0)
                if len(P[0])==len(P[1])==1:
                    (i,j),=P[0];(p,q),=P[1]
                    if i!=p and j!=q:row['pair']=1 if i==j else -1
                row.update(read=0,local=0,prefChange=0,anyW=0,private=0)
                # A and B both see the original future. Remove only the pool at the fork.
                a=h
                for d in range(1,5):
                    wa=tri(a);wz=tri(z)
                    def link(w):return {(i,j) for i in [0,1] for j in [0,1] if w(L[i],idx[b],R[j])}
                    U,V=link(wa),link(wz)
                    row['read']|=int(bool(U))
                    if U!=V and not row['local']:row['local']=d
                    def sign(T):
                        q=sum(1 if i==j else -1 for i,j in T)
                        return (q>0)-(q<0)
                    row['prefChange']|=int(sign(U)!=sign(V))
                    if not row['anyW'] and diff(a,z):row['anyW']=d
                    a=step(a,O[t+d]);z=step(z,O[t+d])
                    if d==1:
                        row['private']=int(any((a[-1][i]^z[-1][i])>>q&1 for i in L for q in R))
                out.append(row)
    return out
if __name__=='__main__':
    with Pool(5) as pool:rows=sum(pool.map(run,SONGS),[])
    assert len({(r['song'],r['tick'],r['b']) for r in rows})==66
    with open('pool.csv','w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
    for k in (4,8):
        for sym in (1,0):
            for unique in (0,1):
                q=[r for r in rows if r['k']==k and r['sym']==sym and (not unique or r['distinct'])]
                print(k,sym,unique,len(q),{a:sum(bool(r[a]) for r in q) for a in list(rows[0])[13:]})
