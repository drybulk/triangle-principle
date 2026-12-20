"""Song 46, switch renewal at a common point, suppress A once and vary access."""
import csv
from pathlib import Path
from itertools import combinations
from importlib import import_module
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play
reference = import_module('studies.022.ttl').step
K = 4


def update(g, f, mode, blocked=frozenset(), skip=frozenset(), obs=()):
    # Triple witnesses are computed before any edge is removed.
    read = set()
    next_f = set(obs)
    for a, b in f:
        for m, c in g:
            if b == m and a != c and (m, c) not in blocked:
                next_f.add((a, c))
                read.update(((a, b), (b, c)))
    reset = next_f - g.keys()
    if mode in ('active', 'both'):
        reset |= next_f
    if mode in ('read', 'both'):
        reset |= read - skip
    next_g = {e: v-1 for e, v in g.items() if v > 1}
    next_g.update(dict.fromkeys(reset, K))
    return next_g, next_f & next_g.keys(), read


def orbit(g, f, mode, blocked=frozenset(), skip=frozenset()):
    path, seen = [], {}
    while True:
        state = frozenset(g.items()), frozenset(f)
        if state in seen:
            t = seen[state]
            return path[:t], path[t:]
        seen[state] = len(path)
        ng, nf, read = update(g, f, mode, blocked, skip)
        path.append((g, f, read))
        g, f = ng, nf


def play46(mode):
    g, f = {}, set()
    song = next(s for s in SONGS if s['id'] == 46)
    for _, _, obs in play(song, rate=4):
        ng, nf, _ = update(g, f, mode, obs=obs)
        if mode == 'active':
            assert (ng, nf) == reference(g, f, obs, K)
        g, f = ng, nf
    return orbit(g, f, mode)


def label(edges):
    return '|'.join(sorted(y for x, y in edges if x == 'A'))


def run():
    before, fixed = play46('active')
    assert (len(before), len(fixed)) == (4, 1)
    g, f, _ = fixed[0]
    assert g == dict.fromkeys(f, K) and len(g) == 32
    row = sorted(e for e in f if e[0] == 'A')
    assert len(row) == 6
    for mode in ('active', 'read', 'both'):
        for n in range(7):
            for cut in combinations(row, n):
                for kind in (['none'] if not cut else ['block', 'skip']):
                    b = set(cut) if kind == 'block' else set()
                    s = set(cut) if kind == 'skip' else set()
                    history, cycle = orbit(g, f - set(row), mode, b, s)
                    assert all(not label(h) for _, h, _ in history + cycle)
                    # A's stored outgoing set can only decrease in the absence of activity.
                    assert len({label(a) for a, _, _ in cycle}) == 1
                    reads = set.union(*(r for _, _, r in cycle))
                    assert label(reads) == label(cycle[0][0])
                    surviving = '|'.join(sorted({x for _, h, _ in cycle for x, y in h}))
                    yield (mode, kind, label(cut), len(history), len(cycle), label(reads),
                           '|'.join(str(len(a)) for a, _, _ in cycle),
                           '|'.join(str(len(h)) for _, h, _ in cycle), surviving)


def switch():
    # First leave the unmodified active rule in place for t ticks after muting.
    g, f, _ = play46('active')[1][0]
    f = {edge for edge in f if edge[0] != 'A'}
    links = {('AA','c#'), ('c#','AA')}
    for t in range(14):
        for mode in ('read', 'both'):
            history, cycle = orbit(g, f, mode)
            origins = {x for _, h, _ in cycle for x, y in h}
            assert origins == ({'AA','B','c#','e'} if t < 4 else {'B','e'} if t < 8 else set())
            if 4 <= t < 8:
                for a, h, r in cycle:
                    assert links <= r - h
                    for link in links:
                        for key in ('blocked', 'skip'):
                            _, last = orbit(a, h, mode, **{key:{link}})
                            assert last == [({}, set(), set())]
                    for last_origin in ('B','e'):
                        left = {e for e in h if e[0] == last_origin}
                        _, last = orbit(a, left, mode)
                        assert all(links <= read - fire and {x for x,y in fire} == {last_origin}
                                   for age, fire, read in last)
            if t == 7:
                following, active, _ = update(g, f, 'active')
                assert active == f and g.keys() - following.keys() == links
                # At t=8 restore only stored lifetimes, not activity, holding other ages fixed.
                for subset in [set(), *({e} for e in links), links]:
                    restored = following | dict.fromkeys(subset, 1)
                    _, last = orbit(restored, active, mode)
                    assert {x for _, h, _ in last for x, y in h} == (origins if subset == links else set())
            yield (mode,t,len(history),len(cycle),'|'.join(sorted(origins)),
                   '|'.join(str(len(a)) for a, _, _ in cycle),
                   '|'.join(str(len(h)) for _, h, _ in cycle))
        g, f, _ = update(g, f, 'active')


if __name__ == '__main__':
    with (HERE / 'cuts.csv').open('w', newline='') as out:
        w = csv.writer(out, lineterminator='\n')
        w.writerow('mode intervention targets onset period stored_read_A stored active origins'.split())
        w.writerows(run())
    with (HERE / 'switch.csv').open('w', newline='') as out:
        w=csv.writer(out,lineterminator='\n')
        w.writerow('mode switch onset_since_switch period origins stored active'.split())
        w.writerows(switch())
    for mode in ('active', 'read', 'both'):
        _, cycle = play46(mode)
        print('from score onset',mode,[(len(g), len(f)) for g,f,r in cycle])
