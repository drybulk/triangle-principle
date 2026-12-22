from pathlib import Path
import sys,csv,random
from itertools import permutations,product
from collections import Counter,deque
from multiprocessing import Pool
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'036'))
from worlds import worlds,SONGS,play
from functools import lru_cache
@lru_cache(None)
def pitch(a):
    if isinstance(a,int):return a
    n=a.count(a[0])
    return (48-12*(n-1) if a[0].isupper() else 60+12*(n-1))+dict(C=0,D=2,E=4,F=5,G=7,A=9,B=11)[a[0].upper()]+a.count('#')-a.count('-')
@lru_cache(None)
def perms(m,n):
    if m>n:return [tuple((j,i) for i,j in p) for p in perms(n,m)]
    return [tuple(enumerate(v)) for v in permutations(range(n),m)]
def optimal(L,R,mode,g,w):
    pairs=perms(len(L),len(R))
    if mode=='M':return pairs
    a={(i,j):tuple({'E':x==y,'A':-(pitch(x)-pitch(y))**2 if 'A' in mode else 0,
                    'G':g(x,y),'W':w(x,y)}[k] for k in mode)
       for i,x in enumerate(L) for j,y in enumerate(R)}
    if not a:return pairs
    val=[tuple(map(sum,zip(*(a[e] for e in p)))) for p in pairs]
    hi=max(val)
    return [p for p,v in zip(pairs,val) if v==hi]
def common(P):
    return set.intersection(*map(set,P))
def bits(x):
    while x:
        v=x&-x;yield v.bit_length()-1;x-=v
class Engine:
    def __init__(self,n,xor):
        self.h=deque([[0]*n for _ in range(4)],maxlen=4);self.xor=xor
    def read(self):
        f=self.h[-1];g=[a|b|c|d for a,b,c,d in zip(*self.h)]
        w=[0]*len(f)
        for i,r in enumerate(f):
            z=0
            if self.xor:
                for j in bits(r):z|=g[j]^f[j]
                for j in bits(g[i]^r):z|=f[j]
            else:
                for j in bits(r):z|=g[j]
            w[i]=z&~(1<<i)
        return g,w
def run(arg):
    world,s,t,x,rule,clock,mode,how,seed=arg
    rng=random.Random(410000*s+seed)
    X=[sorted(a for a in row if a!='rest') for row in x]
    if world=='bach':truth=[o for _,j,o in play(SONGS[s-1]) if j]
    else:truth=[{(a,b) for a,b in product(l,r) if a!=b} for l,r in zip(X,X[1:])]
    ix={a:i for i,a in enumerate(sorted(set().union(*X)))}
    eng=Engine(len(ix),rule=='XOR')
    def has(v):return lambda a,b:bool(v[ix[a]]&(1<<ix[b]))
    c=Counter(dict.fromkeys('rows multi changed truth proposed right candidates hit onsetPred onsetHit onsetTruth skipped ties'.split(),0))
    last=0
    for j,(L,R,o) in enumerate(zip(X,X[1:],truth)):
        now=t[j] if clock=='score' else j+1
        for _ in range(now-last-1):eng.h.append(eng.read()[1])
        last=now
        g,w=eng.read()
        if o:
            c['truth']+=len(o);c['candidates']+=sum(map(int.bit_count,g));c['hit']+=sum(has(g)(a,b) for a,b in o)
        # Destination prediction conditional only on the last observed row.
        mask=0
        for a in L:mask|=g[ix[a]]
        c['onsetPred']+=mask.bit_count();c['onsetTruth']+=len(set(R))
        c['onsetHit']+=sum(bool(mask&(1<<ix[b])) for b in set(R))
        allpairs={(a,b) for a,b in product(L,R) if a!=b}
        if mode=='truth':obs=o
        elif mode=='all':obs=allpairs
        else:
            P=optimal(L,R,mode,has(g),has(w))
            sets=[{(L[i],R[k]) for i,k in p if L[i]!=R[k]} for p in P]
            obs=common(sets) if how=='hold' else rng.choice(sets)
            c['skipped']+=len(set.union(*sets)-common(sets))
            c['ties']+=any(q!=sets[0] for q in sets)
        c['rows']+=1;c['multi']+=len(perms(len(L),len(R)))>1;c['changed']+=obs!=allpairs
        c['proposed']+=len(obs);c['right']+=len(obs&o)
        for a,b in obs:w[ix[a]]|=1<<ix[b]
        eng.h.append(w)
    return dict(world=world,song=s,rule=rule,clock=clock,mode=mode,how=how,seed=seed,**c)
def save(name,rows):
    with open(name+'.csv','w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
modes=['all','truth','M','E','G','W','EGW','A','AGW','EGWA']
if __name__=='__main__':
    jobs=[]
    for world in ['bach','piano']:
        for s,t,x in worlds(world):
            for rule,clock,mode in product(['G3','XOR'],['score','row'] if world=='bach' else ['row'],modes):
                if world=='piano' and mode=='truth':continue
                for seed in ([-1] if mode in ['all','truth'] else [-1,0,1,2]):
                    jobs.append((world,s,t,x,rule,clock,mode,'hold' if seed<0 else 'force',seed))
    with Pool(7) as p:rows=p.map(run,jobs,chunksize=10)
    import pandas as pd
    d=pd.DataFrame(rows)
    keys=list(d.columns[:7]);keys.remove('song')
    a=d.drop(columns='song').groupby(keys).sum().reset_index()
    a.to_csv('trial.csv',index=False)
    d[(d.clock=='score')&(d.seed==-1)].to_csv('songs.csv',index=False)
    a=a.drop(columns='seed').groupby(keys[:-1]).mean()
    for name,n,m in [('prec','hit','candidates'),('rec','hit','truth'),('linkP','right','proposed'),('linkR','right','truth'),('nextP','onsetHit','onsetPred'),('nextR','onsetHit','onsetTruth')]:a[name]=100*a[n]/a[m]
    a.round(5).to_csv('summary.csv')
