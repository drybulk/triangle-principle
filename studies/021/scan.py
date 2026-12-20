import csv, sys, itertools
from pathlib import Path
from concurrent.futures import ProcessPoolExecutor

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play


def bits(n):
    while n:
        bit = n & -n
        yield bit.bit_length() - 1
        n -= bit


def advance(s, rule, inputs=(), mute=-1):
    g, f = s
    p = [0] * len(g)
    # Rows of legal second premises for inactive and active first edges
    cold = f if rule & 2 else None
    hot = (
        g
        if rule & 5 == 5
        else f if rule & 4 else [x ^ y for x, y in zip(g, f)] if rule & 1 else None
    )
    for a, active in enumerate(f):
        row = 0
        if hot:
            for b in bits(active):
                row |= hot[b]
        if cold:
            for b in bits(g[a] ^ active):
                row |= cold[b]
        p[a] = row & ~(1 << a)
    for a, b in inputs:
        p[a] |= 1 << b
    h = tuple(x | y for x, y in zip(g, p))
    if mute >= 0:
        p[mute] = 0
    return h, tuple(p)


def orbit(s, r, mute=-1, limit=10000):
    path = []
    seen = {}
    while s not in seen:
        if len(path) >= limit:
            return None, None
        seen[s] = len(path)
        path.append(s)
        s = advance(s, r, mute=mute)
    i = seen[s]
    return path[i:], i


def size(g):
    return sum(x.bit_count() for x in g)


def frames(d, r, rate):
    v = sorted(set(itertools.chain.from_iterable(d["seq"])) - {"rest"})
    ids = {x: i for i, x in enumerate(v)}
    s = ((0,) * len(v),) * 2
    for j, t, obs in play(d, rate):
        incoming = tuple(sorted((ids[x], ids[y]) for x, y in obs))
        s = advance(s, r, incoming)
        yield j, t, v, incoming, s


def run(args):
    r, rate = args
    with (HERE / f"songs-{rate}-{r}.csv").open("w") as o:
        w = csv.writer(o, lineterminator="\n")
        w.writerow(
            "song nodes tick observed stored active onset period final min_active max_active ever always".split()
        )
        for d in SONGS:
            observed = set()
            for j, t, v, L, s in frames(d, r, rate):
                observed.update(L)
                if L:
                    last = s
                    tick = j
            cycle, i = orbit(last, r)
            row = [d["id"], len(v), tick, len(observed), size(last[0]), size(last[1])]
            if not cycle:
                w.writerow(row + [-1] * 7)
                continue
            g = cycle[0][0]
            all_f = [a for h, a in cycle]
            counts = list(map(size, all_f))
            any_on = [0] * len(v)
            all_on = list(g)
            for f in all_f:
                for k, x in enumerate(f):
                    any_on[k] |= x
                    all_on[k] &= x
            w.writerow(
                row
                + [
                    i,
                    len(cycle),
                    size(g),
                    min(counts),
                    max(counts),
                    size(any_on),
                    size(all_on),
                ]
            )


if __name__ == "__main__":
    with ProcessPoolExecutor(max_workers=5) as pool:
        list(pool.map(run, [(r, k) for k in [4, 8] for r in range(1, 8)]))
