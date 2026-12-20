"""Unbounded integer reconstruction of G3, including the multiplicities of coincident events."""
from study import here,r,import_module
from collections import Counter,defaultdict
import csv
step=import_module('studies.025.reference25').step
names,seq=r.bach(19)
target=('c','A')
def lag(e,seed):
    j=names.index(e[0])*len(names)+names.index(e[1])
    x=j+seed*100003
    x=((x^(x>>16))*0x7feb352d)&0xffffffff
    x=((x^(x>>15))*0x846ca68b)&0xffffffff
    return 5 if x>>31 else 3

age,f={},set()
for t in range(1,max(seq)+1):
    age,f,_=step(age,f,seq.get(t,()),8,5,'active','base')

def replay(seed,pre,only,policy,row):
    g={e:4*x for e,x in age.items()}
    pending={e:Counter({lag(e,seed):1}) for e in f}
    peak,limit=len(f),-1
    hist=[];events=[];snapshots=[];firings=[]
    for t in range(1,pre+513):
        due={e:v[t] for e,v in pending.items() if v[t]}
        out=defaultdict(set)
        for b,c in g:out[b].add(c)
        w={(a,b,c) for a,b in due for c in out[b] if c!=a}
        proposals=Counter()
        for a,b,c in w:proposals[a,c]+=due[a,b]
        for e in due:
            del pending[e][t]
            if not pending[e]:del pending[e]
        for e,v in proposals.items():
            g[e]=t+32
            p=policy if t>pre and (not only or e==target) else 0
            if p==0 and e in pending:continue
            if p==1:pending.pop(e,None)
            pending.setdefault(e,Counter())[t+lag(e,seed)]+=v if p==2 else 1
        g={e:x for e,x in g.items() if x>t}
        if t<=pre:continue
        size=sum(sum(x.values()) for x in pending.values())
        peak=max(peak,size)
        if size>=10**12 and limit<0:limit=t-pre
        hist.append(w)
        events.append(set(due))
        firings.append(due.get(target,0))
        snapshots.append((frozenset(g),frozenset(pending)))
    assert size>=0 and min(size,10**12)==int(row['queued']) and limit==int(row['limit'])
    assert (len(g),len(pending))==(int(row['g']),int(row['f']))
    span=int(row['span']);entry=int(row['entry'])
    assert hist[entry:-span]==hist[entry+span:]
    window=hist[entry:entry+span]
    active=set.intersection(*(set(x[1]) for x in snapshots[entry:entry+span]))
    starved=active-set.union(*events[entry:entry+span])
    assert len(starved)==int(row['starved'])
    assert sum(x!=window[(j+15)%span] for j,x in enumerate(window))==int(row['shift'])
    if seed==1 and only:
        assert set(firings[32:])==[{0,1},{0},{0,5}][policy]
    if policy==2 and not only:
        # A recurrent pair of outgoing choices inside the same strongly connected component.
        # From c->u any one of two other vertices may be chosen indefinitely.
        from itertools import combinations
        choices=next(h for h in combinations(sorted(out.keys()-{'c'}),3)
                     if all(('c',x) in pending and (x,y) in g for x in h for y in h if x!=y))
        assert all(x[0]==frozenset(g) for x in snapshots[entry:])
        assert all(len(x)==len(window[0]) for x in window)
    else:choices=()
    return [seed,pre,only,policy,size,peak,len(starved),len(window[0]),' '.join(choices)],frozenset(g)

if __name__=='__main__':
    final=set()
    with open(here/'counts19.csv','w') as file:
        writer=csv.writer(file,lineterminator='\n')
        writer.writerow('seed pre only policy queued_exact peak_exact starved first_w branching_nodes'.split())
        for row in csv.DictReader(open(here/'results.csv')):
            if row['song']=='19':
                values,graph=replay(*(int(row[x]) for x in ['seed','pre','only','policy']),row)
                final.add(graph);writer.writerow(values)
    assert len(final)==1
