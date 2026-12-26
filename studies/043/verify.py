"""Literal sets, no bit rows. Check a deterministic sample and all restoration witnesses."""
from pathlib import Path
import sys,pandas as pd
from collections import deque, defaultdict,Counter
from multiprocessing import Pool
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play
def read(h,xor):
    g=set.union(*h);f=h[-1]
    adj=defaultdict(set)
    for a,b in g:adj[a].add(b)
    w={(a,b,c) for a,b in (g if xor else f) for c in adj[b] if a!=c and (not xor or ((a,b) in f)!=((b,c) in f))}
    return g,w
def step(h,w,o):
    h.append({(a,c) for a,b,c in w}|o)
def check(r):
    tr=list(play(SONGS[r.song-1],r.rate));t=r.t
    h=deque([set()]*r.k,maxlen=r.k)
    for _,_,o in tr[:t-1]:
        g,w=read(h,r.xor)
        step(h,w,o)
    g,w=read(h,r.xor)
    tri=r.a,r.b,r.c;e=r.a,r.c
    assert e not in g and tri in w
    full=h.copy();cut=h.copy()
    step(full,w,tr[t-1][2]);step(cut,w-{tri},tr[t-1][2])
    G,W=read(full,r.xor);C,V=read(cut,r.xor)
    assert G^C=={e} and C<G
    uses={p for p in W if e in (p[:2],p[1:])}
    assert W-V==uses and len(uses)==r.uses
    step(full,W,tr[t][2]);step(cut,V,tr[t][2])
    new=(set.union(*full)-set.union(*cut))-G
    assert len(new)==r.must
    if r.restore:
        d=r.witness
        added={(r.a,d),(d,r.c)}-g
        assert len(added)==1
        h[0]=h[0]|added
        _,R=read(h,r.xor)
        assert (r.a,d,r.c) in R
    if r.target:
        for _,_,o in tr[t+1:r.target-1]:
            for h in [full,cut]:step(h,read(h,r.xor)[1],o)
        i=max(j for _,j,_ in tr[:r.target-1])
        L=SONGS[r.song-1]['seq'][i-1]
        a,b=[{e for e in set.union(*h) if e[0] in L} for h in (full,cut)]
        o=tr[r.target-1][2]
        assert (len(a),len(b),len(a&o),len(b&o))==(r.N,r.M,r.H,r.J)
    return True
if __name__=='__main__':
    from types import SimpleNamespace
    d=pd.read_csv('events.csv',keep_default_na=False)
    z=d[(d.rate==4)&(d.must>0)]
    u=pd.concat([z.groupby(['song','xor','k']).head(1),z[z.restore>0]]).drop_duplicates()
    with Pool(6) as p:print(sum(p.map(check,[SimpleNamespace(**x) for x in u.to_dict('records')])))
