"""G3. One read per active edge, one clock advance per whole bundle."""
import sys
from pathlib import Path
from itertools import permutations
from random import Random
from collections import Counter,defaultdict
from functools import lru_cache
import csv
D=Path(__file__).resolve().parent
sys.path[:0]=[str(D.parent/'037'),str(D.parent/'038')]
from prepare import midi
from sample import inputs,edges
empty=frozenset()
def tracks():
    for w,i,L,t,x in inputs():
        if w=='text':continue
        if w=='bach':
            from score import SONGS,play
            s=[frozenset(o) for _,_,o in play(SONGS[i-1])]
            ticks=list(range(1,len(s)+1))
        else:s=list(map(frozenset,edges(w,x)[1:]));ticks=t
        for k in ([8,4] if w=='bach' else [4]):
            yield w,i,k,s,ticks
def start(k):return ((empty,)*(k-1),empty)
def raw(o):
    return frozenset((a,b,c) for a,b in o for m,c in o if m==b and a!=c)
def hide(order,paths):
    pos={e:j for j,e in enumerate(order)}
    return frozenset((a,b,c) for a,b,c in paths if pos[a,b]<pos[b,c])
def options(o):
    r=raw(o)
    if not r:return {empty:1}
    z=Counter(hide(p,r) for p in permutations(sorted(o)))
    assert empty in z and r in z
    return z
def masks(o,rngs):
    r=raw(o)
    if not r:return [empty]*8
    s=sorted(o,key=lambda e:(midi(e[0]),midi(e[1]),e))
    return [empty,r,hide(s,r),hide(s[::-1],r)]+[hide(g.sample(s,len(s)),r) for g in rngs]

def step(state,o,mask=empty):
    hist,p=state
    f=p|o
    h=p.union(*hist)
    g=h|o
    out=defaultdict(list)
    for b,c in g:out[b].append(c)
    w={(a,b,c) for a,b in f for c in out[b] if a!=c}
    if mask:
        w.difference_update({(a,b,c) for a,b,c in mask if (a,b) not in p and (b,c) not in h})
    nxt=frozenset((a,c) for a,b,c in w)
    return (hist[1:]+(f,),nxt),g,f,w

def save(name,rows):
    with open(name+'.csv','w',newline='') as f:
        out=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        out.writeheader();out.writerows(rows)
