"""Independent literal sets and absolute deadlines, samples of real score streams."""
from pathlib import Path
import sys,pandas as pd
from collections import defaultdict,Counter
from multiprocessing import Pool
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play

def check(job):
    (song,xor,k,arm),expected=job
    s=SONGS[song-1];G={};F=set();R=set();U=set();L=set();n=0
    for t,j,I in play(s):
        if I:
            a=next(expected);n+=1
            for name,X in [('G',set(G)),('F',F),('R',R),('U',U),('D',{e for e,v in G.items() if v[1]=='D'})]:
                X={e for e in X if e[0] in L}
                assert len(X)==a[name+'n'] and len(X&I)==a[name+'h'],(job[0],t,name)
        if j:L=set(s['seq'][j-1])
        adj=defaultdict(set)
        for x,y in G:adj[x].add(y)
        W=[(x,y,z) for x,y in (G if xor else F) for z in adj[y] if x!=z and (not xor or ((x,y) in F)!=((y,z) in F))]
        P=Counter((x,z) for x,y,z in W)
        for x,y,z in W:
            R.update([(x,y),(y,z)])
            if P[x,z]==1 and (x,z) not in G and (x,z) not in I:U.update([(x,y),(y,z)])
        for e in P.keys()|I:
            typ=G.get(e,(0,'-'))[1]
            if arm=='fixed':
                G[e]=t+k,('O' if e in I else 'D' if typ=='-' else typ)
            elif e in I:
                long=typ=='L' or arm.startswith('all') or (typ=='D' and arm.startswith('world')) or (typ=='O' and arm.startswith('repeat'))
                G[e]=(t+32,'L') if long else (t+k,'O')
            elif e not in G:
                G[e]=t+(k if arm=='noRenew' else int(arm[-1])),'D'
        G={e:v for e,v in G.items() if v[0]>t}
        R.intersection_update(G);U.intersection_update(G)
        F=(P.keys()|I)&G.keys()
    return n
if __name__=='__main__':
    d=pd.read_csv('ticks.csv')
    tasks=[(key,iter(a.to_dict('records'))) for key,a in d[d.song.isin([1,10,35])].groupby(['song','xor','k','arm'])]
    with Pool(6) as p:print(len(tasks),sum(p.map(check,tasks)))
