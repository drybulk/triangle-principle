"""Alternative clock: a union of the last k active sets, no TTL counters."""
import csv,sys,itertools,operator
from functools import reduce
from pathlib import Path
from concurrent.futures import ProcessPoolExecutor
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]))
from score import SONGS,play

def join(history):
    return tuple(map(lambda r:reduce(operator.or_,r),zip(*history)))

def step(history,obs,rule):
    g=join(history)
    f=history[-1]
    p=[0]*len(g)
    # G3 reads active first edges. XOR selects edges from the opposite class.
    idle=[x^y for x,y in zip(g,f)]
    for i,mask in enumerate(f if rule==5 else g):
        while mask:
            b=mask&-mask
            j=b.bit_length()-1
            p[i]|=g[j] if rule==5 else (idle[j] if f[i]&b else f[j])
            mask-=b
        p[i]&=~(1<<i)
    for x,y in obs:p[x]|=1<<y
    return history[1:]+(tuple(p),)

def count(rows):return sum(x.bit_count() for x in rows)

def closure(n,inputs):
    r=[0]*n
    for u,v in inputs:r[u]|=1<<v
    for i in range(n):
        for j,x in enumerate(r):
            if x>>i&1:r[j]|=r[i]
    return sum((x&~(1<<i)).bit_count() for i,x in enumerate(r))

def exact(s):
    covered=(0,)*len(s[0])
    key=[]
    for f in reversed(s):
        key.append(tuple(x & ~y for x,y in zip(f,covered)))
        covered=tuple(x|y for x,y in zip(f,covered))
    return tuple(key)

def trial(config):
    rate,rule,k=config
    for_song=[]
    for d in SONGS:
        v=sorted(set(itertools.chain.from_iterable(d['seq']))-{'rest'})
        ids={x:i for i,x in enumerate(v)}
        n=len(v);observed=set()
        s=((0,)*n,)*k
        for j,t,L in play(d,rate):
            obs=[(ids[x],ids[y]) for x,y in L]
            observed.update(obs)
            s=step(s,obs,rule)
        seen={};path=[]
        while exact(s) not in seen:
            if len(path)>=10000:raise RuntimeError((config,d['id']))
            seen[exact(s)]=len(path);path.append(s)
            s=step(s,(),rule)
        cycle=path[seen[exact(s)]:]
        graphs=[join(x) for x in cycle]
        g=graphs[0]
        asymmetric=any((g[i]>>j&1)!=(g[j]>>i&1) for i in range(n) for j in range(i))
        trap=any(any(st[-1]) and st[-1]==join(st) for st in path) and not any(g)
        for_song.append([rate,rule,k,d['id'],closure(n,observed),count(g),int(asymmetric),len(cycle),len(set(graphs)),','.join(str(count(st[-1])) for st in cycle),int(trap)])
    return for_song

if __name__=='__main__':
    configs=[(r,m,k) for r,ks in [(4,[1,2,3,4,5,6,8,12]),(8,[2,4,6,8,10,12,16])] for m in (5,3) for k in ks]
    with ProcessPoolExecutor(max_workers=4) as pool,(HERE/'scan.csv').open('w') as o:
        w=csv.writer(o,lineterminator='\n')
        w.writerow('rate rule ttl song closure stored asymmetric period distinct_G activities trap'.split())
        for rows in pool.map(trial,configs):
            w.writerows(rows);o.flush()
