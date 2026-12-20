"""Recheck Neon song 1 and the study 025 baseline. Time 0 follows the score."""
from pathlib import Path
import sys
from statistics import mean

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from score import SONGS, play

notes = sorted(set(x for row in SONGS[0]['seq'] for x in row) - {'rest'})
N = len(notes)
zero = (0,)*N
black = tuple(1<<i for i in range(N))


def count(rows):
    return sum(map(int.bit_count, rows))


def step(state, incoming=zero, protect=True):
    g,f,hist=state
    proposed,used=[0]*N,[0]*N
    nw=0
    for i in range(N):
        m=g[i]
        while m:
            bit=m&-m
            j=bit.bit_length()-1
            z=((g[j]^f[j]) if f[i]&bit else f[j]) & ~black[i]
            m-=bit
            if z:
                nw+=z.bit_count()
                proposed[i]|=z
                used[i]|=bit
                used[j]|=z
    if protect:
        y=tuple((x&~u)|v for x,u,v in zip(proposed,used,incoming))
    else:
        y=tuple((x|v)&~u for x,u,v in zip(proposed,used,incoming))
    hist=hist[1:]+(y,)
    store=tuple(a|b|c|d|e|h|i|j for a,b,c,d,e,h,i,j in zip(*hist))
    return (store,y,hist),nw,count(proposed)


def gaps(x,y):
    return sum((a^b).bit_count() for a,b in zip(x,y))


def exact(state):
    # F can be perturbed while the most recent refresh still counts in G.
    _, f, hist = state
    seen = list(zero)
    layers = []
    for frame in reversed(hist):
        layers.append(tuple(x & ~y for x, y in zip(frame, seen)))
        for i, row in enumerate(frame):
            seen[i] |= row
    return f, tuple(layers)


def run(protect):
    s=zero,zero,(zero,)*8
    for _,_,obs in play(SONGS[0],4):
        inputs=[0]*N
        for x,y in obs:
            inputs[notes.index(x)]|=black[notes.index(y)]
        s=step(s,inputs,protect)[0]
    print('protect',protect,'G0',count(s[0]),flush=True)
    states=[s]
    rows=[]
    for t in range(1,10001):
        before=s[0]
        s,nw,nc=step(s)
        g,f,h=s
        states.append(s)
        rows.append((count(g),count(f),nw,nc,
                     sum((a&~b).bit_count() for a,b in zip(g,before)),
                     sum((b&~a).bit_count() for a,b in zip(g,before))))
        if not any(g):break
    print('first zero F, G',next(i for i,z in enumerate(states) if not any(z[1])), t,flush=True)
    assert t==(6789 if protect else 5529) and not any(g) and s==step(s)[0]
    for start,end in [(1,300),(1,500),(1,2000),(1000,2000)]:
        print(start,end,'G F W conclusions birth expiry (min, max, mean)',
              [(min(xs),max(xs),round(mean(xs),3)) for xs in zip(*rows[start-1:end])],flush=True)
    g,f,h=states[500]
    print('G,F at t=500',count(g),count(f),flush=True)
    targets={(i,j) for i,x in enumerate(f) for j,b in enumerate(black) if x&b}
    assert ((notes.index('B'),notes.index('AA')) in targets)==protect
    stats={d:[] for d in (20,200)}
    merged=[]
    for i,j in sorted(targets):
        a=list(f)
        a[i]^=black[j]
        u=g,tuple(a),h
        selected=(notes[i],notes[j])==('B','AA')
        diffs=[]
        equal_at=None
        for d,v in enumerate(states[501:701],1):
            u=step(u)[0]
            dg,df=gaps(u[0],v[0]),gaps(u[1],v[1])
            diffs.append((dg,df))
            if not dg and not df and equal_at is None and exact(u)==exact(v):equal_at=d
            if d in stats:
                stats[d].append(tuple(max(col) for col in zip(*diffs)))
        if equal_at:merged.append(equal_at)
        if selected:
            print('B→AA: equal including remaining TTL',equal_at)
            print('G differences in first 20', [d for d,(dg,_) in enumerate(diffs[:20],1) if dg])
            print('B→AA: t501..520',diffs[:20], 'first G difference',
                  next((d for d,(dg,df) in enumerate(diffs,1) if dg),None),
                  'max G,F over 200',stats[200][-1],flush=True)
    print('merged by 20, 200',sum(t<=20 for t in merged),len(merged))
    for d,ds in stats.items():
        print(d,'N, unchanged G and <=1 F, any G change, max G/F',
              len(ds),sum(g==0 and f<=1 for g,f in ds),
              sum(g>0 for g,f in ds),tuple(max(col) for col in zip(*ds)),flush=True)


if __name__=='__main__':
    run(True)
    run(False)
