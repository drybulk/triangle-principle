"""Independent named-edge replay for Chorales 12 and 38. No input after score end."""
from collections import defaultdict, Counter
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from score import SONGS, play


def step(state, number, k, policy, inputs=(), eternal=False):
    age, f = state
    outgoing = defaultdict(set)
    for a,b in age:
        outgoing[a].add(b)
    if number == 12:  # XOR, both
        w={(a,b,c) for a,b in age for c in outgoing[b]
           if a!=c and ((a,b) in f) != ((b,c) in f)}
    else:  # G3, active
        assert number == 38
        w={(a,b,c) for a,b in f for c in outgoing[b] if a!=c}
    novel={(a,b,c) for a,b,c in w if (a,c) not in age}
    source=novel if policy.startswith('novel_') else w
    raw={(a,c) for a,b,c in w}.union(inputs)
    if policy.endswith('ignite'):
        fire=raw|({(b,c) for a,b,c in source}-f)
    elif policy.endswith('suppress'):
        fire=raw-{e for a,b,c in source for e in ((a,b),(b,c))}
    else:
        assert policy=='base'
        fire=raw
    reset=fire if number==38 else fire|{e for a,b,c in w for e in ((a,b),(b,c))}
    if eternal:
        new=dict.fromkeys(age.keys()|reset,k)
    else:
        new={e:t-1 for e,t in age.items() if t>1}
        new.update(dict.fromkeys(reset,k))
    return (new,fire),w,novel,fire^raw


def orbit(state, number, k, policy, eternal=False):
    seen, path={}, []
    while True:
        age,f=state
        key=frozenset(age.items()),frozenset(f)
        if key in seen:
            j=seen[key]
            return path[:j],path[j:]
        seen[key]=len(path)
        if len(path)>10000:
            raise RuntimeError((number,k,policy))
        state,w,novel,changed=step(state,number,k,policy,eternal=eternal)
        path.append((age,f,w,novel,changed))


def wp(c):
    ws=[s[2] for s in c]
    return next(d for d in range(1,len(ws)+1) if len(ws)%d==0 and ws[d:]==ws[:-d])


def replay(number,k,policy):
    state=({},set())
    events=[]
    for t,_,inputs in play(next(d for d in SONGS if d['id']==number),8 if number==12 else 4):
        state,w,novel,changed=step(state,number,k,policy,inputs)
        events.append((novel,changed))
    transient,cycle=orbit(state,number,k,policy)
    events.extend((n,d) for g,f,w,n,d in transient)
    print(number,k,policy,'end',t,'onset',len(transient),'period',len(cycle),'W',wp(cycle),
          'G',sorted({len(s[0]) for s in cycle}),'F',sorted({len(s[1]) for s in cycle}),
          'W counts',sorted({len(s[2]) for s in cycle}),
          'cycle births/changes',sum(bool(s[3]) for s in cycle),sum(bool(s[4]) for s in cycle),
          'before cycle first/last change',next((i for i,(_,d) in enumerate(events,1) if d),None),
          max((i for i,(_,d) in enumerate(events,1) if d),default=None),
          'last birth',max((i for i,(n,_) in enumerate(events,1) if n),default=None),
          'changed ticks',sum(bool(d) for _,d in events),
          'eternal',dict(Counter(wp(orbit(s[:2],number,k,policy,True)[1]) for s in cycle)))
    return cycle


def compare(number,k):
    reference={p:replay(number,k,p) for p in ('base','ignite','suppress','novel_ignite','novel_suppress')}
    if number==12:
        graphs=set()
        for phase,s in enumerate(reference['ignite']):
            expected=14 if len(s[1]) in (154,39) else 2
            for eternal in (False,True):
                _,tail=orbit(s[:2],number,k,'base',eternal)
                assert wp(tail)==expected
                graphs.update(frozenset(x[0]) for x in tail)
            print('manual phase',phase,'F',len(s[1]),'W',expected)
        assert len(graphs)==1
        target=graphs.pop()
        assert len(target)==176
        for s in reference['ignite']:
            expected=14 if len(s[1]) in (154,39) else 2
            before,after=orbit(s[:2],12,k,'novel_ignite')
            extra={('e','f#'),('e','g'),('f','f#')}
            assert wp(after)==2 and all(g.keys()==target|extra for g,*_ in after)
            changes=[(i,q) for i,q in enumerate(before,1) if q[4]]
            assert len(changes)==2
            i,q=changes[0]
            assert len(q[3])==17 and q[4]=={('g','f#'),('B','c#')}
            assert changes[1][1][4]=={('f#','g')}
            a,f=step(q[:2],12,k,'novel_ignite')[0]
            for e in sorted(q[4]):
                # Remove a single ignition but leave storage and lifetimes unchanged.
                _,result=orbit((a,f-{e}),12,k,'novel_ignite')
                graph=target if e==('g','f#') else target|extra
                assert all(g.keys()==graph for g,*_ in result)
                assert wp(result)==(expected if e==('g','f#') else 2)
                print('switch F',len(s[1]),'tick',i,'skip',e,'W',wp(result),'G',len(graph))
        for policy,c in reference.items():
            print('vs. 176',policy,sorted({(len(g.keys()-target),len(target-g.keys())) for g,*_ in c}))
        assert all(g.keys()==reference['base'][0][0].keys()
                   for p in ('novel_ignite','novel_suppress') for g,*_ in reference[p])
        assert all(wp(reference[p])==2 for p in ('base','novel_ignite','novel_suppress'))
    else:
        assert wp(reference['suppress'])==2*(k+1)
        for p in ('novel_ignite','novel_suppress'):
            assert reference[p]==reference['base']
        for s in reference['suppress']:
            for p in ('base','novel_suppress'):
                _,tail=orbit(s[:2],38,k,p)
                assert wp(tail)==2 and all(len(g)==12 for g,*_ in tail)
    return reference


if __name__=='__main__':
    for number,ks in ((12,(10,12)),(38,(6,8))):
        for k in ks:
            compare(number,k)
