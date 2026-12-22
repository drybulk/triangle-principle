import sys
from pathlib import Path
from itertools import combinations
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play
for s in SONGS:
    rows=list(play(s))
    notes=sorted(set(a for r in s['seq'] for a in r)-{'rest'})
    n=len(notes)
    print(s['id'],n,len(rows))
    for t,j,o in rows:
        obs={};vert=set()
        if j:
            x,y=s['seq'][j-2:j]
            for v,(a,b) in enumerate(zip(x,y)):
                if a!=b and 'rest' not in (a,b):obs[a,b]=obs.get((a,b),0)|(1<<v)
            vert=set(combinations(sorted(set(y)-set(x)-{'rest'}),2))
        assert set(obs)==o
        if not o:vert.clear()
        ix=lambda a,b:n*notes.index(a)+notes.index(b)
        print(len(obs),*(k for e,v in sorted(obs.items()) for k in (ix(*e),v)),len(vert),*(ix(*e) for e in sorted(vert)))
