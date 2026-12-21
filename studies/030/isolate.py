from witness import *
from importlib import import_module
from collections import Counter
import csv

def fifteen():
    g,f,v={},set(),{}
    seq={t:x for t,_,x in play(SONGS[14],4)}
    for t in range(1,64):
        g,f,v=apply(g,v,candidates(g,f,v),seq[t])
    trials=[]
    for b in ['G','c#']:
        assert ('g',b) in f
        w=candidates(g,f-{('g',b)},v)
        y,h,z=apply(g,v,w,seq[64])
        trials.append(((y,h,z),{e:w[e] for e in h-g.keys()-seq[64]}))
    (s,m),(u,n)=trials
    print('full face difference',[(e,m[e],n[e]) for e in m if m[e]!=n[e]])
    assert s[:2]==u[:2] and set(m)==set(n)
    assert [e for e in m if m[e]!=n[e]]==[('g','E')]
    assert m['g','E']=={'c#'} and n['g','E']=={'G'}
    assert s[2].items()^u[2].items()=={(('g','E'),x) for x in ('G','c#')}
    assert (len(s[0]),len(s[1]))==(32,13)
    print('age64',len(s[0]),len(s[1]),s[2].items()^u[2].items())
    for off in [True,False]:
        for j,(a,b) in enumerate(zip(*(follow(x,seq,64,off) for x in (s,u))),65):
            if j==65:assert a[0]^b[0]=={('g','E','G')}
            if j<68:assert a[1:3]==b[1:3]
            if j==68:assert a[1]^b[1]=={('g','G')}
            if j<75:assert a[2].keys()==b[2].keys()
            if j==75:assert a[2].keys()^b[2].keys()=={('g','G')}
            if j<=75:print(off,j,'W',sorted(a[0]^b[0])[:6],'F',sorted(a[1]^b[1]),'G',sorted(a[2].keys()^b[2].keys()))
            if j==75:break

def nineteen():
    # Preserve all the 29th study alarms, vary only the relation of c->A.
    sys.path.insert(0,str(here.parent/'029'))
    from verify19 import age,f,lag,target
    def replay(via,keep):
        g={e:4*x for e,x in age.items()}
        q=defaultdict(set)
        for e in f:q[lag(e,1)].add(e)
        v={}
        for t in range(1,513):
            w=candidates(g,q.pop(t,set()),v)
            if t==3:
                assert target in g and w[target]=={'B-','G','d','e','e-'}
                if via:v[target]=via
            elif target in w and not keep:v.clear()
            for e in w:
                g[e]=t+32
                q[t+lag(e,1)].add(e)
            g={e:r for e,r in g.items() if r>t}
            if target not in g:v.clear()
            yield ({(a,b,c) for (a,c),bs in w.items() for b in bs},frozenset(w),g.copy(),frozenset((x,e) for x in q for e in q[x]))
    with open(here/'case19.csv','w') as file:
        print('hold,via,changed_W,changed_conclusions,changed_age,changed_q,changed_G,removed_W',file=file)
        for keep in (False,True):
            ref=list(replay(None,keep))
            for b in ('B-','G','d','e','e-'):
                counts=Counter()
                for x,y in zip(ref,replay(b,keep)):
                    for j in range(4):counts[j]+=x[j]!=y[j]
                    counts[4]+=x[2].keys()!=y[2].keys()
                    counts[5]+=len(x[0]-y[0])
                assert counts[0]>0 and counts[3]>0 and counts[4]==0
                print(int(keep),b,*(counts[j] for j in range(6)),sep=',',file=file)
if __name__=='__main__':
    fifteen();nineteen()
