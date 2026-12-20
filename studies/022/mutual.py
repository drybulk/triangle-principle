"""Independent rate-4 audit. A state records the last k activations, oldest first.
The union is storage. Muting bypasses only the first-premise read for one tick.
No external inputs are replayed in the intervention or baseline probes.
phase=-1: a snapshot after a nonempty input. phase>=0: all phases of
the final orbit (the tick and row columns still refer to the end of play).
directions includes both directions of reciprocal pairs; transient_directions
separately counts effects of muting an origin that dies even without intervention.
both_full, one_full, neither_full count reciprocal pairs by whether muting either
endpoint leads to complete extinction of activity. ">" separates unordered names.
mutual_cuts.csv gives every initial cut affecting another surviving origin,
and every cut at a terminal phase. Baseline extinction needs no intervention
because there is no surviving origin to lose.
"""
from pathlib import Path
import sys,csv
from functools import reduce
from operator import or_
from itertools import combinations
ROOT=Path(__file__).resolve().parent
sys.path.insert(0,str(ROOT.parents[1]))
from score import SONGS,play

def bits(w):
    while w:
        b=w&-w
        yield b.bit_length()-1
        w-=b

def study(song,k,out,detail):
    events=list(play(song,4))
    names=sorted({v for _,_,edges in events for e in edges for v in e})
    n=len(names)
    mask=(1<<n)-1
    shifts=range(0,n*n,n)
    def tick(h,stim=0,mute=0):
        g=reduce(or_,h)
        f=h[-1]&~mute
        storage=[(g>>i)&mask for i in shifts]
        for x,i in enumerate(shifts):
            a=(f>>i)&mask
            if not a:continue
            paths=0
            while a:
                b=a&-a
                paths|=storage[b.bit_length()-1]
                a-=b
            stim|=(paths&~(1<<x))<<i
        return h[1:]+(stim,)
    def cycle(h):
        seen={}
        while h not in seen:
            seen[h]=len(seen)
            h=tick(h)
        return list(seen)[seen[h]:]
    def origins(h):
        return {x for x,i in enumerate(shifts) if (h[-1]>>i)&mask}
    def label(xs):
        return '|'.join(names[x] for x in sorted(xs))
    def probe(h,phase=-1):
        orbit=cycle(h)
        base=origins(orbit[0])
        assert all(origins(q)==base for q in orbit)
        lost={}
        for x in sorted(origins(h)):
            if not base and phase<0:continue
            child=cycle(tick(h,mute=mask<<(x*n)))
            left=origins(child[0])
            assert left<=base-{x}
            lost[x]=base-left-{x}
            if lost[x] or phase>=0:
                detail.writerow([k,song['id'],j,t,phase,label(base),names[x],int(x in base),label(lost[x]),label(left),int(not left),len(child)])
        direct=sum(map(len,lost.values()))
        pairs=[(x,y) for x,y in combinations(sorted(base),2) if y in lost[x] and x in lost[y]]
        full=sum(len(lost[x])==len(lost[y])==len(base)-1 for x,y in pairs)
        one=sum((len(lost[x])==len(base)-1) != (len(lost[y])==len(base)-1) for x,y in pairs)
        other=sum(len(lost[x]) for x in lost if x not in base)
        out.writerow([k,song['id'],j,t,phase,len(orbit),len(base),reduce(or_,orbit[0]).bit_count(),direct-other,other,len(pairs),full,one,len(pairs)-full-one,'|'.join(names[x]+'>'+names[y] for x,y in pairs)])
    h=(0,)*k
    for j,t,L in events:
        h=tick(h,sum(1<<(names.index(a)*n+names.index(b)) for a,b in L))
        if L:probe(h)
    for i,q in enumerate(cycle(h)):probe(q,i)

if __name__=='__main__':
    with (ROOT/'mutual.csv').open('w',newline='') as a,(ROOT/'mutual_cuts.csv').open('w',newline='') as b:
        out=csv.writer(a,lineterminator="\n");detail=csv.writer(b,lineterminator="\n")
        out.writerow('ttl song tick row phase period alive store directions transient_directions pairs both_full one_full neither_full mutual_pairs'.split())
        detail.writerow('ttl song tick row phase baseline muted baseline_survivor lost_others remaining extinct period'.split())
        for k in (4,5,6):
            for song in SONGS:study(song,k,out,detail)
            a.flush();b.flush()
            print('completed',k,flush=True)
