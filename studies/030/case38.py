"""Study 26 song 38. Isolate the retained origin of one conclusion."""
import sys
from pathlib import Path
from importlib import import_module

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
ref = import_module('studies.026.reference26')
TARGET = ('BB-', 'GG')
VIA = ('AA-', 'FF')


def old(age, f, obs=()):
    return ref.step(age, f, obs, 5, 3, 'active', 'suppress')


def initial():
    g, f = {}, set()
    for t, _, obs in ref.play(ref.SONGS[37], 4):
        g, f, _ = old(g, f, obs)
    assert t == 152
    for _ in range(4):
        g, f, _ = old(g, f)
    assert TARGET not in g
    g, f, w = old(g, f)
    assert {b for a,b,c in w if (a,c) == TARGET} == set(VIA)
    assert len(g) == 98 and len(f) == 78 and TARGET in f
    return g, f


def move(g, f, via, freeze):
    """Recompute feedback from the filtered W, discarding reference outputs."""
    a, b, w = old(g, f)
    if via is not None:
        x, z = TARGET
        w -= {(x,z,via), (via,x,z)}
    new = {(i,j,k) for i,j,k in w if (i,k) not in g}
    h = {(i,k) for i,_,k in w} - {e for i,j,k in new for e in ((i,j),(j,k))}
    d = {e:t-1 for e,t in g.items() if t > 1}
    d.update(dict.fromkeys(h, 5))
    if via is None:
        assert (d,h) == (a,b)
    if freeze:
        d = dict.fromkeys(g.keys() | h, 5)
    return d, h, w


def replay(start, via=None, freeze=False, single_tick=None):
    g, f = start
    seen = {}
    states = {}
    tick = 158
    while True:
        # No early cycle declaration while the one-time intervention is pending.
        if single_tick is None or tick > single_tick:
            key = frozenset(g.items()), frozenset(f), via
            if key in seen:
                cycle = [states[t] for t in range(seen[key], tick)]
                return states, ref.previous.period([s['W'] for s in cycle])
            seen[key] = tick
        use = via if single_tick in (None, tick) else None
        d, h, w = move(g, f, use, freeze)
        states[tick] = dict(W=w, F=h, TTL=d, G=set(d), new=set(d)-set(g))
        if TARGET not in d or single_tick == tick:
            via = None
        g, f = d, h
        tick += 1
        assert tick < 10000


def main():
    start = initial()
    for frozen in (False, True):
        base, period = replay(start, freeze=frozen)
        assert period == 6
        branches = []
        for via, other in (VIA, VIA[::-1]):
            single, period = replay(start, via, frozen)
            branches.append(single)
            assert period == 1
            for t in (158, 159):
                assert base[t]['W'] - single[t]['W'] == {('BB-', 'GG', via)}
                assert not single[t]['W'] - base[t]['W']
            assert base[158]['TTL'] == single[158]['TTL']
            assert base[158]['F'] == single[158]['F']
            assert {b for a,b,c in single[158]['W'] if (a,c)==('BB-',via)} == {other}
            assert base[159]['F'] ^ single[159]['F'] == {('BB-', via)}
            first, p = replay(start, via, frozen, 158)
            assert p == 6 and all(first[t] == base[t] for t in base if t > 158)
            second, p = replay(start, via, frozen, 159)
            assert p == 1 and second[158] == base[158]
            assert second[159] == single[159]
            if not frozen:
                assert single[167]['new'] == {('BB-', other), ('GG', via)}
                for path, stop in ((single,179),(second,173)):
                    assert next(t for t,s in path.items() if not s['F']) == stop
                    assert next(t for t,s in path.items() if not s['G']) == stop+4
            else:
                for path in (base, single, second):
                    assert all(s['G'] == set(start[0]) for s in path.values())
        a, b = branches
        changes = {key:next((t for t in a if t in b and a[t][key]!=b[t][key]), None)
                   for key in ('W','F','TTL','G','new')}
        print('freeze',frozen,'first difference',changes)
        assert changes == dict(W=158, F=159, TTL=None if frozen else 159,
                               G=None if frozen else 165, new=None if frozen else 167)
        x,y = a[max(a)], b[max(b)]
        diff = [len(x[key]^y[key]) for key in ('W','F','G')]
        print('terminal symmetric differences W,F,G', diff)
        assert diff == ([86,8,0] if frozen else [0,0,0])


if __name__ == '__main__':
    main()
