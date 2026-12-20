"""Perturb only F at t=0. A clamp holds selected stored premises without firing."""
import csv
from itertools import combinations
import sys
from pathlib import Path
from ttl import step
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play


def orbit(age, f, k, rule=5, clamp=()):
    seen, path = {}, []
    while True:
        key = frozenset(age.items()), frozenset(f)
        if key in seen:
            i = seen[key]
            return i, path[i:]
        seen[key] = len(path)
        path.append((age, f))
        age, f = step(age, f, (), k, rule)
        age.update(dict.fromkeys(clamp, k))


def run():
    for song, k, rule, rate in [(46,4,5,4),(21,5,5,4),(21,6,5,4),(29,5,5,4),(55,6,3,8)]:
        age, f = {}, set()
        for _, _, obs in play(next(d for d in SONGS if d['id']==song), rate):
            age, f = step(age, f, obs, k, rule)
        _, cycle = orbit(age, f, k, rule)
        # Switch the same state to infinite storage, including the observed F.
        for phase,(age,f) in enumerate(cycle):
            start, eternal = orbit(dict.fromkeys(age), f, None, rule)
            assert start==0 and len(eternal)==len(cycle)
            for j,(g,h) in enumerate(eternal):
                a,b=cycle[(phase+j)%len(cycle)]
                assert g.keys()==a.keys() and h==b
            if rule!=5:
                continue
            for x in sorted({u for u,v in f}):
                row={e for e in f if e[0]==x}
                hold={e for e in age if e[0]==x}
                cases=[('mute', '-', row, set()), ('hold_all','-',row,hold)]
                cases.extend(('mute_one',e[1],{e},set()) for e in sorted(row))
                cases.extend(('hold_one',e[1],row,{e}) for e in sorted(hold))
                if song == 46 and x == 'A':
                    cases.extend(('hold_pair','|'.join(e[1] for e in pair),row,set(pair))
                                 for pair in combinations(sorted(hold),2))
                for kind,target,off,clamp in cases:
                    start,tail=orbit(age,f-off,k,rule,clamp)
                    survivors=sorted({u for g,h in tail for u,v in h})
                    yield song,k,phase,x,kind,target,start,len(tail),len(tail[0][0]),len(tail[0][1]),'|'.join(survivors)


if __name__ == '__main__':
    with (HERE/'causal.csv').open('w',newline='') as out:
        w=csv.writer(out,lineterminator='\n')
        w.writerow('song ttl phase origin mode target onset period stored active survivors'.split())
        w.writerows(run())
