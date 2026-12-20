"""Remove one source's current activity, never its stored edges. No future input."""
import csv
import itertools
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play


def bits(value):
    while value:
        bit = value & -value
        yield bit.bit_length() - 1
        value -= bit


def encode(edges, ids):
    rows = [0] * len(ids)
    for a, b in edges:
        rows[ids[a]] |= 1 << ids[b]
    return tuple(rows)


def advance(state, incoming, block=None):
    g, f = state
    following = list(incoming)
    for a, row in enumerate(f):
        for b in bits(row):
            # Optional intervention blocks only x's new edges as y's second premises.
            following[a] |= block[2] if block and a == block[1] and b == block[0] else g[b]
        following[a] &= ~(1 << a)
    return tuple(x | y for x, y in zip(g, following)), tuple(following)


def orbit(state, block=None):
    zero = (0,) * len(state[0])
    path, seen = [], {}
    while state not in seen:
        seen[state] = len(path)
        path.append(state)
        state = advance(state, zero, block)
    return path, seen[state]


def at(run, t):
    path, i = run
    return path[t if t < i else i + (t-i) % (len(path)-i)]


def remove(state, x):
    g, f = state
    return g, f[:x] + (0,) + f[x+1:]


def compare(ref, alt, y):
    # A row recurs with period dividing the period of the full state.
    import math
    end = max(ref[1], alt[1]) + math.lcm(len(ref[0])-ref[1], len(alt[0])-alt[1])
    first = next((t for t in range(1, end) if at(ref,t)[1][y] != at(alt,t)[1][y]), 0)
    lost = bool(ref[0][-1][1][y]) and not alt[0][-1][1][y]
    changed = ref[0][-1][0][y] != alt[0][-1][0][y]
    return first, int(lost), int(changed)


def inspect(state):
    g, f = state
    ref = orbit(state)
    active = [x for x, row in enumerate(f) if row]
    for x in active:
        if ref[0][-1][0][x] == g[x]:
            continue  # No new x edge can transmit an effect to another source.
        alt = orbit(remove(state, x))
        for y in active:
            if x == y:
                continue
            first, lost, stored = compare(ref, alt, y)
            if not first:
                continue
            direct = orbit(state, (x, y, g[x]))
            dfirst, dlost, _ = compare(ref, direct, y)
            # By the time storage stops growing no other source is needed.
            last = 0
            if lost:
                while not orbit(remove(at(ref,last),x))[0][-1][1][y]:
                    last += 1
                    assert last <= ref[1]
            yield x, y, first, lost, stored, dfirst, dlost, last


def samples(rate):
    for song in SONGS:
        names = sorted(set(itertools.chain.from_iterable(song["seq"])) - {"rest"})
        ids = {name:i for i,name in enumerate(names)}
        state = ((0,)*len(names),)*2
        for tick, row, edges in play(song, rate):
            state = advance(state, encode(edges, ids))
            if edges:
                yield song["id"], tick, row, names, state


def scan(rate):
    with (HERE / f"effects-{rate}.csv").open("w", newline="") as out:
        w = csv.writer(out, lineterminator="\n")
        w.writerow("song tick row x y first lost stored direct_first direct_lost independent_after".split())
        for song, tick, row, names, state in samples(rate):
            for x,y,*info in inspect(state):
                w.writerow([song,tick,row,names[x],names[y],*info])


if __name__ == "__main__":
    for rate in (4,8,0):
        scan(rate)
