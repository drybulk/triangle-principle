"""Voice partitions at d in chorale 34. G3, 4 ticks of active renewal."""
from pathlib import Path
from collections import defaultdict, deque
from fractions import Fraction
from itertools import product, combinations
import csv, json
BASE = Path(__file__).resolve().parent
DATA = BASE.parents[1]/'data'
song = json.loads((DATA/'notes.json').read_text())[33]
notes = song['seq']
ticks = [int(Fraction(t)*4) for t in json.loads((DATA/'starts.json').read_text())['34']]
assert len(ticks) == len(notes) and ticks[46] == 86 and ticks[-1] == 204
assert notes[45:47] == [['GG','D','d','b'],['BB','d','g','b']]
assert {v for row in notes for v,p in enumerate(row,1) if p=='d'} == {2,3,4}

def inputs(base, groups, pivot):
    def point(p,v):
        return (p, next(g for g in groups.split('/') if str(v) in g)
                if p==pivot else str(v) if base=='split' else '*')
    seq = [set() for _ in range(ticks[-1]+1)]
    for t,before,after in zip(ticks[1:],notes,notes[1:]):
        for v,(p,q) in enumerate(zip(before,after),1):
            if p != q and 'rest' not in (p,q):
                seq[t].add((point(p,v),point(q,v)))
    return seq,point

def project(g):
    return {(p,q) for (p,_),(q,_) in g if p!=q}

def run(base,groups,stop,cut=False,pivot='d'):
    seq,point=inputs(base,groups,pivot)
    path=point('D',2),point('d',2),point('g',3)
    hist=deque([frozenset()]*4, maxlen=4)
    prop=frozenset()
    states={}
    ans=dict(base=base,pivot=pivot,groups=groups,stop=stop,cut=int(cut))
    times=[]
    for t in range(1,stop+1025):
        obs=seq[t] if t<=stop else set()
        f=prop | obs
        hist.append(f)
        g=frozenset().union(*hist)
        outgoing=defaultdict(set)
        for b,c in g:outgoing[b].add(c)
        w={(a,b,c) for a,b in f for c in outgoing[b] if a!=c}
        if t==86:
            assert (path in w)==(point('d',2)==point('d',3))
            if cut:w.remove(path)
            ans.update(read=int(path in w),G86=len(g),F86=len(f),W86=len(w))
        prop=frozenset((a,c) for a,b,c in w)
        if t==86:ans['proposed']=int(('D','g') in project(prop))
        if t<stop:continue
        state=tuple(hist)
        if state in states:
            times=times[states[state]-stop:]
            ans.update(first=states[state],period=t-states[state],
                       Wperiod=next(h for h in range(1,len(times)+1)
                                    if all(y==times[(i+h)%len(times)] for i,y in enumerate(times))),
                       G=len(g),F=len(f),W=len(w),pitchG=len(project(g)),pitchF=len(project(f)),
                       selfG=sum(p==q for (p,_),(q,_) in g))
            return ans
        states[state]=t
        times.append(w)
    raise RuntimeError((base,groups,stop))

if __name__=='__main__':
    rows=[run(b,g,t) for b,g,t in product(['merged','split'],['234','23/4','24/3','2/34','2/3/4'],[86,204])]
    rows.extend(run(b,g,t,True) for b,g,t in product(['merged','split'],['234','23/4'],[86,204]))
    with (BASE/'case34.csv').open('w',newline='') as out:
        writer=csv.DictWriter(out,fieldnames=list(rows[0]),lineterminator='\n')
        writer.writeheader()
        writer.writerows(rows)
    voices=defaultdict(set)
    for row in notes:
        for v,p in enumerate(row,1):
            if p!='rest':voices[p].add(str(v))
    trials=[]
    for p,vs in sorted(voices.items()):
        for a,b in combinations(sorted(vs),2):
            groups='/'.join([a+b]+sorted(vs-{a,b}))
            trials.append(run('split',groups,204,pivot=p))
    with (BASE/'case34single.csv').open('w',newline='') as out:
        writer=csv.DictWriter(out,fieldnames=list(trials[0]),lineterminator='\n')
        writer.writeheader()
        writer.writerows(trials)
