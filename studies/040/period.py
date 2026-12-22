"""Independent, voice-labelled replay of every split XOR cycle."""
from pathlib import Path
from collections import deque
from math import lcm
import sys,csv
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play
def period(x):
    return next(i for i in range(1,len(x)+1) if all(a==b for a,b in zip(x,x[i:]+x[:i])))
def replay(s,v,k):
    h=deque([frozenset()]*k,maxlen=k);obs=[]
    for t,j,_ in play(s):
        y=set()
        if j:
            a,b=[r[v] for r in s['seq'][j-2:j]]
            if a!=b and 'rest' not in (a,b):y.add((a,b))
        obs.append(y)
    seen={};states=[]
    for j in range(len(obs)+513):
        q=tuple(h)
        if j>=len(obs) and q in seen:
            u=seen[q];return u,states[u:]
        g=frozenset().union(*h);f=h[-1]
        out={}
        for a,b in g:out.setdefault(a,[]).append(b)
        w={(a,b,c) for a,b in g for c in out.get(b,[]) if a!=c and (((a,b) in f)!=((b,c) in f))}
        if j>=len(obs):
            seen[q]=len(states);states.append((g,f,w))
        h.append(frozenset({(a,c) for a,b,c in w}|(obs[j] if j<len(obs) else set())))
    raise AssertionError
if __name__=="__main__":
    rows=[]
    for r in csv.DictReader(open('tail.csv')):
        if r['arm']!='split' or r['mode']!='XOR':continue
        i=int(r['song']);k=int(r['k'])
        x=[replay(SONGS[i-1],v,k) for v in range(4)]
        p=lcm(*(len(s) for _,s in x));assert p==int(r['period'])
        def at(t,v,j):
            a,u=x[v];return u[(t-a)%len(u)][j]
        def union(t,j):return set().union(*(at(t,v,j) for v in range(4)))
        assert len(union(64,0))==int(r['G64']) and len(union(64,1))==int(r['F64'])
        W=[period([a[2] for a in z]) for _,z in x]
        g0=max(a for a,_ in x)
        pitch=[period([union(t,j) for t in range(g0,g0+p)]) for j in range(3)]
        rows.append(dict(song=i,k=k,period=p,W=lcm(*W),**{'voice'+str(j+1):a for j,a in enumerate(W)},pitchG=pitch[0],pitchF=pitch[1],pitchW=pitch[2]))
    with open('period.csv','w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
        for a in rows:
            if a['period']>2:print(a)
