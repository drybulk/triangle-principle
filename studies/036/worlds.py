from pathlib import Path
from collections import defaultdict,Counter
from itertools import groupby,product
from random import Random
import sys
H=Path(__file__).resolve().parent
sys.path[:0]=[str(H.parents[1]),str(H.parent/'029')]
from score import SONGS,play
import piano

def trail(s,rng):
    # Random Hierholzer traversal. Not uniform on distinct paths.
    adj=defaultdict(list)
    for x,y in zip(s,s[1:]):adj[x].append(y)
    for v in adj.values():rng.shuffle(v)
    p=[s[0]];z=[]
    while p:
        q=adj[p[-1]]
        if q:p.append(q.pop())
        else:z.append(p.pop())
    z.reverse()
    assert z[0]==s[0] and z[-1]==s[-1] and len(z)==len(s)
    return z

def worlds(name):
    if name=='bach':
        for s in SONGS:
            ts=[t for t,row,o in play(s) if row]
            yield s['id'],ts,list(map(tuple,s['seq']))
    elif name=='piano':
        x=[(t,tuple(sorted(set(r[2] for r in v)))) for t,v in groupby(piano.notes,key=lambda r:r[0])]
        yield 1,[t for t,o in x[1:]],[o for t,o in x]
    else:
        for i,line in enumerate((H/'text36.txt').read_text().splitlines(),1):
            x=[(int(k),) for k in line.split()]
            if len(x)>1:yield i,list(range(1,len(x))),x

def render(name,ts,x,mode='real',rng=None):
    if mode=='path':x=trail(x,rng)
    if mode=='parts':
        x=list(zip(*(trail(s,rng) for s in zip(*x))))
    link=product if name=='piano' else zip
    v=[{(a,b) for a,b in link(l,r) if a!=b and a!='rest' and b!='rest'} for l,r in zip(x,x[1:])]
    if mode=='time':
        ix=[i for i,o in enumerate(v) if o];u=[v[i] for i in ix];rng.shuffle(u)
        for i,o in zip(ix,u):v[i]=o
    return [(t,o) for t,o in zip(ts,v) if o]
LENGTH={'bach':8,'piano':384,'text':8}
