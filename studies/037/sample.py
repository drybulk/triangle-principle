"""A row is a real last edge and an open target a. No inference engine."""
from pathlib import Path
import sys,csv
from collections import defaultdict
from itertools import product,groupby
import pandas as pd
from random import Random
D=Path(__file__).resolve().parent
sys.path.insert(0,str(D.parent/'036'))
from worlds import worlds,trail,LENGTH

def inputs():
    for name,L in LENGTH.items():
        for i,t,x in worlds(name):
            yield name,i,L,t,x
    with open(D/'extra.csv') as f:
        for w,rows in groupby(csv.DictReader(f),lambda r:r['work']):
            z=defaultdict(set)
            for r in rows:z[int(r['t'])].add(int(r['pitch']))
            ts=sorted(z)
            yield w,1,384,ts[1:],[tuple(sorted(z[t])) for t in ts]

def edges(w,x):
    link=zip if w in ('bach','text') else product
    return [set()]+[{(a,b) for a,b in link(l,r) if a!=b and 'rest' not in (a,b)} for l,r in zip(x,x[1:])]

def rows(w,i,L,times,x):
    ts=[-10**9]+times
    es=edges(w,x)
    # Future label via backward scan. Delays reference original rows, including empty ones.
    future={}; labels={}
    for j in range(len(x)-1,0,-1):
        for b,c in es[j]:
            labels[j,c]={a:(ts[h]-ts[j],int(h==j+1)) for a,h in future.get(c,{}).items() if ts[h]<=ts[j]+L}
        for b,c in es[j]:
            future.setdefault(b,{})[c]=future.setdefault(c,{})[b]=j
    contexts=defaultdict(list); targets=defaultdict(set)
    nodes={}; heard={}; pairs={}; directed={}
    for j in range(1,len(x)):
        t=ts[j]
        if t+L>ts[-1]:break
        for a in x[j]:heard[a]=t
        for a,b in es[j]:
            nodes[a]=nodes[b]=j
            pairs[a,b]=pairs[b,a]=directed[a,b]=t
        if t-L<ts[1]:continue
        active={a:h for a,h in nodes.items() if ts[h]>=t-L}
        present={a for a,v in heard.items() if v>=t-L}
        for b,c in sorted(es[j]):
            key=x[j],b,c
            vals={}
            for a,h in active.items():
                if a in (b,c) or pairs.get((a,c),-10**9)>=t-L:continue
                pre=pairs.get((a,b),-10**9)
                if pre==t:continue
                r=1 if pre>=t-L else 2
                if r==1:targets[key].add(a)
                orient=0 if r==2 else int(directed.get((a,b))==pre)+2*int(directed.get((b,a))==pre)
                vals[a]=(r,t-ts[h],j-h,t-pre if r==1 else -1,orient)
            contexts[key].append((j,vals,present|active.keys()))
    for key,reps in contexts.items():
        row,b,c=key
        for j,vals,present in reps:
            for a in targets[key]-present:vals[a]=(3,-1,-1,-1,0)
            for a,(r,age,steps,lag,orient) in vals.items():
                delay,im=labels[j,c].get(a,(0,0))
                yield (w,i,L,ts[j],str(row),b,c,a,int(a in row),r,age,steps,lag,orient,delay,im)

cols='world id L t row b c a both r age steps lag orient delay im'.split()
def sample(w,i,L,t,x):
    d=pd.DataFrame(rows(w,i,L,t,x),columns=cols)
    d['hit']=(d.delay>0).astype(int)
    d['late']=d.hit-d.im
    d['bin']=d.age//max(1,L//8)
    return d
if __name__=='__main__':
    for w,z in groupby(inputs(),lambda v:v[0]):
        d=pd.concat([sample(*u) for u in z],ignore_index=True)
        print(w,len(d),d.r.value_counts().to_dict(),flush=True)
        d.to_pickle(w+'.pkl')
