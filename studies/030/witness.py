"""Find matched states by omitting one actual firing at a time in the score.
Synchronous G3 birth, k=8. No graph is constructed for the search."""
from pathlib import Path
import sys
from collections import defaultdict
from itertools import combinations
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]))
from score import SONGS,play

def candidates(g,f,via):
    out=defaultdict(list);paths=defaultdict(set)
    for b,c in g:out[b].append(c)
    for a,b in f:
        for c in out[b]:
            if a!=c and via.get((a,b))!=c and via.get((b,c))!=a:
                paths[a,c].add(b)
    return paths

def apply(g,via,paths,ext):
    h=set(paths)|ext
    y={e:u-1 for e,u in g.items() if u>1}
    y.update(dict.fromkeys(h,8))
    z={e:b for e,b in via.items() if e in y}
    for e in h-g.keys()-ext:
        if len(paths[e])==1:z[e]=next(iter(paths[e]))
    return y,h,z

def follow(state,seq,t,off):
    g,f,v=state
    for j in range(t+1,t+33):
        w=candidates(g,f,v)
        g,f,v=apply(g,v,w,set() if off else seq.get(j,set()))
        yield {(a,b,c) for (a,c),bs in w.items() for b in bs},f,g,v

def matches(song):
    seq={t:v for t,_,v in play(song,4)}
    g,f,v={},set(),{}
    for t,ext in seq.items():
        w=candidates(g,f,v)
        y,h,z=apply(g,v,w,ext)
        # Per source, how many other conclusions or birth pointers would change?
        essential=defaultdict(list)
        for (a,c),bs in w.items():
            if (a,c) in ext:continue
            if len(bs)==1 or (len(bs)==2 and (a,c) not in g):
                for b in bs:essential[a,b].append(c)
        for a,c in sorted(h-g.keys()-ext):
            bs=w[a,c]
            if len(bs)!=2:continue
            b,d=sorted(bs)
            if not ((c,b) in y or (c,d) in y):continue
            if essential[a,b]!=[c] or essential[a,d]!=[c]:continue
            forks=[apply(g,v,candidates(g,f-{(a,x)},v),ext) for x in [d,b]]
            assert all((p,q,u)==(y,h,{**z,(a,c):x}) for (p,q,u),x in zip(forks,[b,d]))
            diffs=[]
            for off in [True,False]:
                first=[0]*4
                for j,(m,n) in enumerate(zip(*(follow(s,seq,t,off) for s in forks)),1):
                    for i,pair in enumerate([(m[0],n[0]),(m[1],n[1]),(m[2],n[2]),(m[2].keys(),n[2].keys())]):
                        if not first[i] and pair[0]!=pair[1]:first[i]=j
                    if first[3] or m[1:]==n[1:]:break
                diffs+=first
            if diffs[0]:yield [len(y),song['id'],t,a,b,d,c,len(h),*diffs]
        g,f,v=y,h,z

if __name__=='__main__':
    import csv
    with open(here/'matches.csv','w') as f:
        wr=csv.writer(f,lineterminator='\n')
        wr.writerow('g,song,t,a,b1,b2,c,f,off_W,off_F,off_age,off_G,on_W,on_F,on_age,on_G'.split(','))
        for s in SONGS:
            rows=sorted(matches(s))
            wr.writerows(rows)
            f.flush()
