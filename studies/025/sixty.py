"""Song 60. Independent named-edge G3 implementation with both TTL, k=5."""
from collections import defaultdict
from itertools import combinations
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from score import SONGS, play

MODES = ('base', 'ignite', 'suppress', 'active_only')
PAIR = {('A', 'B'), ('B', 'A')}


def tick(state, mode, obs=(), block=()):
    age, f = state
    outgoing = defaultdict(set)
    for b, c in age:
        outgoing[b].add(c)
    w = {(a,b,c) for a,b in f for c in outgoing[b] if a != c}
    second = {(b,c) for a,b,c in w}
    used = {(a,b) for a,b,c in w} | second
    h = set(obs) | {(a,c) for a,b,c in w}
    if mode == 'ignite':
        h |= second - f
    elif mode == 'suppress':
        h -= used
    elif mode == 'active_only':
        h -= used & f
    else:
        assert mode == 'base'
    g = {e:t-1 for e,t in age.items() if t > 1}
    g.update(dict.fromkeys(h | used.difference(block), 5))
    return (g, h), w, len(set(obs)-h)


def listen(mode):
    state, missed = ({}, set()), 0
    for _, _, obs in play(next(x for x in SONGS if x['id']==60), 4):
        state, _, m = tick(state, mode, obs)
        missed += m
    return state, missed


def orbit(state, mode, block=()):
    seen, path = {}, []
    while True:
        key = frozenset(state[0].items()), frozenset(state[1])
        if key in seen:
            i = seen[key]
            return i, path[i:]
        seen[key] = len(path)
        (g,f), w, _ = tick(state, mode, block=block)
        path.append((*state,w))
        state = g,f


def period(items):
    n = len(items)
    return next(d for d in range(1,n+1) if n%d==0 and items[d:]==items[:-d])


def profile(state, mode):
    onset, cycle = orbit(state, mode)
    return [onset, len(cycle), period([w for g,f,w in cycle]),
            sorted({len(g) for g,f,w in cycle}), sorted({len(f) for g,f,w in cycle}),
            sorted({len(w) for g,f,w in cycle})]


def live(state, mode, block=()):
    return any(f for _,f,_ in orbit(state,mode,block)[1])


def subset(state, keep):
    g,f = state
    return {e:g[e] for e in keep}, f.intersection(keep)


def reductions(state, mode):
    results = []
    for n in range(len(state[0])+1):
        for keep in combinations(sorted(state[0]), n):
            if live(subset(state, keep), mode):
                results.append(keep)
        if results:
            return results
    return []



def check():
    _, baseline = orbit(listen('base')[0], 'base')
    assert len(baseline) == 2
    pair2 = {('f#','g'), ('g','f#')}
    for mode in MODES:
        end, missed = listen(mode)
        assert not missed
        print(mode, 'from start', profile(end,mode))
        onset, natural = orbit(end,mode)
        assert onset == 5
        awake = mode == 'ignite'
        if awake:
            assert len(natural) == 2
            assert natural[0][2] == natural[1][2]
            assert natural[0][1] ^ natural[1][1] == pair2
            for a,b,c in natural:
                assert len(a) == 184 and len(c) == 2054
                for e in pair2:
                    assert sum((y,z)==e for x,y,z in c)==13
                    assert all((x,y)!=e and (x,z)!=e for x,y,z in c)
                for e in PAIR:
                    assert live(subset((a,b), a.keys()-{e}),mode)
                assert live((a,{e for e in b if e[0]!='G#'}),mode)
        else:
            assert natural == baseline
        for i,(g,f,w) in enumerate(baseline):
            state = g,f
            involved = {e for a,b,c in w for e in ((a,b),(b,c))}
            assert involved.isdisjoint((a,c) for a,b,c in w)
            assert profile(state,mode) == ([3+i,2,2,[11],[7,8],[7]] if awake
                                           else [0,2,2,[8],[2],[2]])
            initial = reductions(state,mode)
            expected = PAIR | {('G#','A' if i else 'B')}
            assert initial == [tuple(sorted(expected))]
            print(mode, 'switch', i, profile(state,mode), 'minimal seed', initial[0])
            _, recurrent = orbit(state,mode)
            if awake:
                h = tick(state,mode)[0]
                z = tick(h,mode)[0]
                assert z[0].keys()-g.keys() == ({('A','D')} if i else {('B','AA')})
                if i == 0:
                    # Hold all TTLs fixed and remove only one next activity.
                    no_ignition = h[0],h[1]-{('B','A')}
                    no_conclusion = h[0],h[1]-{('G#','A')}
                    assert ('B','AA') not in tick(no_ignition,mode)[0][0]
                    assert ('B','AA') in tick(no_conclusion,mode)[0][0]
                    assert live(no_ignition,mode) and not live(no_conclusion,mode)
                assert all(a.keys()-g.keys()=={('A','D'),('B','AA'),('B','D')}
                           for a,b,c in recurrent)
            for a,b,c in [(g,f,w), *recurrent]:
                for e in PAIR:
                    assert not live(subset((a,b), a.keys()-{e}),mode)
                    assert live((a,b),mode,{e}) == awake
                assert live((a,b),mode,PAIR) == awake
                assert not live((a,{e for e in b if e[0]!='G#'}),mode)


if __name__=='__main__':
    check()
