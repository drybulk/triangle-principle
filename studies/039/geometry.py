"""Audit the directed paths already present within each real observation."""
from collections import Counter
import csv
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / '037'))
from sample import edges, inputs
from worlds import play, SONGS, piano


def audit(w, i, ts, x):
    obs = edges(w, x)[1:]
    assert len(obs) == len(ts) == len(x)-1
    if w == 'bach':
        assert [(t,o) for t,n,o in play(SONGS[i-1]) if n] == list(zip(ts,obs))
    if w == 'piano':
        assert [piano.seq[t] for t in ts] == obs
    z = Counter()
    for t,left,right,v in zip(ts,x,x[1:],obs):
        l,r = set(left)-{'rest'}, set(right)-{'rest'}
        common = l & r
        pivots = {b for _,b in v} & {b for b,_ in v}
        assert pivots <= common
        paths = {(a,b,c) for a,b in v for x1,c in v if b == x1 and a != c}
        predicted = 0
        for b in pivots:
            prev = {a for a,k in v if k==b}
            after = {c for k,c in v if k==b}
            predicted += len(prev)*len(after)-len(prev & after)
        assert len(paths) == predicted
        if w != 'bach':
            p,q,h = len(l),len(r),len(common)
            assert len(v) == p*q-h
            assert len(paths) == h*((p-1)*(q-1)-(h-1))
            assert all((a,c) in v for a,b,c in paths)
        conclusions = {(a,c) for a,b,c in paths}
        z.update(rows=1,empty=int(not v),single=int(len(v)==1),multi=int(len(v)>1),
                 edges=len(v),overlap=int(bool(common)),pivot=int(bool(pivots)),
                 pathRows=int(bool(paths)),paths=len(paths),
                 conclusions=len(conclusions),absent=len(conclusions-v),
                 absentRows=int(bool(conclusions-v)),
                 monoPair=int(len(l)==len(r)==1 and len(v)==1))
    return z


def main():
    totals = {}
    rows = []
    for w,i,_,ts,x in inputs():
        if w == 'text':
            continue
        z = audit(w,i,ts,x)
        totals.setdefault(w,Counter()).update(z)
        rows.append(dict(world=w,id=i,**z))
    with (HERE/'geometry.csv').open('w',newline='') as f:
        writer = csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        writer.writeheader()
        for w,z in totals.items():
            writer.writerow(dict(world=w,id='all',**z))
            print(w,dict(z))
        writer.writerows(rows)

if __name__=='__main__':
    main()
