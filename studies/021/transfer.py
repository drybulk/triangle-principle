"""Test whether timing is readable through new inferences on the next score."""

from scan import *
from functools import reduce
from operator import or_, and_


def combined(states, fn):
    return [reduce(fn, q) for q in zip(*(s[0] for s in states))]


def watch(ref, alt, schedule, v, r):
    first = strong = 0
    name = ""
    for j, t, L in schedule:
        ref = tuple(advance(s, r, L) for s in ref)
        alt = tuple(advance(s, r, L) for s in alt)
        if not first and {s[0] for s in ref}.isdisjoint(s[0] for s in alt):
            first = j
        if first:
            for sign, U, V in [("+", ref, alt), ("-", alt, ref)]:
                for x, (a, b) in enumerate(zip(combined(U, and_), combined(V, or_))):
                    if a & ~b:
                        return first, j, sign + v[x] + ">" + v[next(bits(a & ~b))]
        if set(ref) == set(alt):
            break
    return first, strong, name


def work(args):
    rate, r = args
    cases = {}
    for x in csv.DictReader((HERE / f"time-{rate}-{r}.csv").open()):
        if x["quietOrbit"] == "1" and x["quietG"] == "0":
            cases.setdefault(int(x["song"]), set()).add(int(x["tick"]))
    with (HERE / f"transfer-{rate}-{r}.csv").open("w") as out:
        w = csv.writer(out, lineterminator="\n")
        w.writerow(
            "song row tick next phases other first_disjoint first_edge edge".split()
        )
        for song, delays in cases.items():
            d = SONGS[song - 1]
            nxt = SONGS[song % len(SONGS)]
            v = sorted(
                set(itertools.chain.from_iterable(d["seq"] + nxt["seq"])) - {"rest"}
            )
            ids = {x: i for i, x in enumerate(v)}
            R = [(j, t, encode_obs(L, ids)) for j, t, L in play(d, rate)]
            future = [(j, t, encode_obs(L, ids)) for j, t, L in play(nxt, rate)]
            prev = ((0,) * len(v),) * 2
            history = [prev]
            for j, t, L in R:
                history.append(advance(history[-1], r, L))
            base, _ = orbit(history[-1], r)
            cache = {}
            for tick in sorted(delays):
                j, t, L = R[tick - 1]
                alt = advance(advance(history[tick - 1], r), r, L)
                for _, _, M in R[tick + 1 :]:
                    alt = advance(alt, r, M)
                cycle, _ = orbit(alt, r)
                assert base[0][0] == cycle[0][0] and set(base) != set(cycle)
                key = frozenset(cycle)
                if key not in cache:
                    cache[key] = watch(base, cycle, future, v, r)
                w.writerow(
                    [song, t, tick, nxt["id"], len(base), len(cycle), *cache[key]]
                )


def encode_obs(obs, ids):
    return tuple((ids[a], ids[b]) for a, b in obs)


if __name__ == "__main__":
    with ProcessPoolExecutor(max_workers=6) as pool:
        list(pool.map(work, [(rate, r) for rate in [4, 8] for r in [3, 1, 2]]))
