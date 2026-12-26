import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play
for s in SONGS:
    sy=sorted(set().union(*s['seq'])-{'rest'})
    for rate in [4,0]:
        rows=list(play(s,rate))
        print(s['id'],rate,len(sy),len(rows),*sy)
        for t,j,o in rows:
            Y=set(s['seq'][j-1])-{'rest'} if j else set()
            print(len(o),*(sy.index(a)*len(sy)+sy.index(c) for a,c in sorted(o)),sum(1<<sy.index(x) for x in Y))
