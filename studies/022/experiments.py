"""Reproducible Study 022 runner (standard library only).

Usage:
    python experiments.py --repo /path/to/triangle-principle
"""
import argparse
from collections import Counter
import itertools
from pathlib import Path
import sys


def bits(n):
    while n:
        b = n & -n
        yield b.bit_length() - 1
        n -= b


def step_bitset(ages, active, incoming, ttl, rule):
    n = len(active)
    g = [0] * n
    for bkt in ages:
        for a in range(n):
            g[a] |= bkt[a]
    p = [0] * n
    if rule == 5:
        for a, act in enumerate(active):
            row = 0
            for b in bits(act):
                row |= g[b]
            p[a] = row & ~(1 << a)
    elif rule == 3:
        cold = active
        hot = [g[a] ^ active[a] for a in range(n)]
        for a, act in enumerate(active):
            row = 0
            for b in bits(act):
                row |= hot[b]
            for b in bits(g[a] ^ act):
                row |= cold[b]
            p[a] = row & ~(1 << a)
    else:
        raise ValueError(f"Unsupported rule: {rule}")
    for a, b in incoming:
        p[a] |= 1 << b
    p_t = tuple(p)
    new_bkts = []
    for r in range(ttl - 1):
        src = ages[r + 1]
        new_bkts.append(tuple(src[a] & ~p[a] for a in range(n)))
    new_bkts.append(p_t)
    return tuple(new_bkts), p_t


def stored_of(ages):
    n = len(ages[0])
    g = [0] * n
    for bkt in ages:
        for a in range(n):
            g[a] |= bkt[a]
    return tuple(g)


def edge_count(g):
    return sum(x.bit_count() for x in g)


def is_symmetric(g):
    for a, row in enumerate(g):
        for b in bits(row):
            if not (g[b] & (1 << a)):
                return False
    return True


def find_orbit(ages, act, ttl, rule, limit=2000):
    seen = {}
    path = []
    s = (ages, act)
    while s not in seen and len(path) < limit:
        seen[s] = len(path)
        path.append(s)
        s = step_bitset(s[0], s[1], (), ttl, rule)
    if s not in seen:
        return None, None
    return path[seen[s]:], seen[s]


def alive_origins(cyc, n):
    mask = 0
    for _, f in cyc:
        for a in range(n):
            if f[a]:
                mask |= 1 << a
    return mask


def transitive_closure_size(n, obs_edges):
    g = [0] * n
    for a, b in obs_edges:
        g[a] |= 1 << b
    changed = True
    while changed:
        changed = False
        for a in range(n):
            row = g[a]
            for b in bits(g[a]):
                row |= g[b]
            row &= ~(1 << a)
            if row != g[a]:
                g[a] = row
                changed = True
    return edge_count(g)


def encode_songs(songs, play_fn, rate):
    encoded = []
    for song in songs:
        v = sorted(set(itertools.chain.from_iterable(song["seq"])) - {"rest"})
        ids = {x: i for i, x in enumerate(v)}
        n = len(v)
        rows = []
        obs_all = set()
        for t, r, inc in play_fn(song, rate=rate):
            e = tuple(sorted((ids[x], ids[y]) for x, y in inc))
            rows.append((t, r, e))
            obs_all.update(e)
        tc = transitive_closure_size(n, obs_all)
        encoded.append((song["id"], v, n, tc, rows))
    return encoded


def run_scan(encoded, rate):
    ttls = [1, 2, 3, 4, 5, 6, 8, 12] if rate == 4 else [2, 4, 6, 8, 10, 12, 16]
    for rule in (5, 3):
        print(f"\n[SCAN] rate={rate}, rule={rule}")
        for ttl in ttls:
            alive = non_sat = asym = 0
            ratios = []
            periods = Counter()
            for sid, v, n, tc, rows in encoded:
                ages = tuple((0,) * n for _ in range(ttl))
                act = (0,) * n
                for _, _, e in rows:
                    ages, act = step_bitset(ages, act, e, ttl, rule)
                cyc, _ = find_orbit(ages, act, ttl, rule)
                g_end = stored_of(cyc[0][0])
                eg = edge_count(g_end)
                if eg > 0:
                    alive += 1
                    periods[len(cyc)] += 1
                    ratios.append(eg / tc)
                    if eg < tc:
                        non_sat += 1
                    if not is_symmetric(g_end):
                        asym += 1
                else:
                    periods["dead"] += 1
            avg_r = sum(ratios) / len(ratios) if ratios else 0.0
            print(f"  ttl={ttl:2d}: alive={alive:2d}, non_sat={non_sat:2d}, asym={asym:2d}, avg_G/TC={avg_r:.3f}, periods={dict(periods)}")


def run_retime(encoded):
    print("\n[RETIME] rate=4, 1-tick observation delay")
    for rule, ttl in [(5, 5), (5, 6), (3, 3), (3, 4)]:
        total = flip = diff_g = diff_f = 0
        songs_g = set()
        for sid, v, n, tc, rows in encoded:
            ages = tuple((0,) * n for _ in range(ttl))
            act = (0,) * n
            history = []
            for t, r, e in rows:
                history.append((ages, act))
                ages, act = step_bitset(ages, act, e, ttl, rule)
            base_cyc, _ = find_orbit(ages, act, ttl, rule)
            base_g = frozenset(stored_of(c[0]) for c in base_cyc)
            base_alive = any(edge_count(g) > 0 for g in base_g)
            base_f = frozenset(c[1] for c in base_cyc)
            for idx, (t, r, e) in enumerate(rows):
                if not e or idx + 1 >= len(rows) or rows[idx + 1][1] != 0:
                    continue
                total += 1
                a, f = history[idx]
                a, f = step_bitset(a, f, (), ttl, rule)
                a, f = step_bitset(a, f, e, ttl, rule)
                for j in range(idx + 2, len(rows)):
                    a, f = step_bitset(a, f, rows[j][2], ttl, rule)
                d_cyc, _ = find_orbit(a, f, ttl, rule)
                d_g = frozenset(stored_of(c[0]) for c in d_cyc)
                d_alive = any(edge_count(g) > 0 for g in d_g)
                if base_alive != d_alive:
                    flip += 1
                    songs_g.add(sid)
                elif base_alive and d_g != base_g:
                    diff_g += 1
                    songs_g.add(sid)
                elif base_alive and frozenset(c[1] for c in d_cyc) != base_f:
                    diff_f += 1
        print(f"  rule={rule}, ttl={ttl}: trials={total}, flip={flip}, diff_G={diff_g}, same_G_diff_F={diff_f}, songs_G={len(songs_g)}/60")


def run_mutual(encoded):
    print("\n[MUTUAL] rate=4, rule=5 (G3) no-input mutual survival dependence")
    for ttl in (4, 5, 6):
        total_states = one_way = mutual = attractor_mutual = 0
        songs_m = set()
        for sid, v, n, tc, rows in encoded:
            ages = tuple((0,) * n for _ in range(ttl))
            act = (0,) * n
            for _, _, e in rows:
                ages, act = step_bitset(ages, act, e, ttl, 5)
                if not e:
                    continue
                total_states += 1
                cyc, _ = find_orbit(ages, act, ttl, 5, limit=500)
                if not cyc:
                    continue
                base = alive_origins(cyc, n)
                if base.bit_count() < 2:
                    continue
                killed_by = {}
                for x in bits(base):
                    if not act[x]:
                        continue
                    fm = list(act)
                    fm[x] = 0
                    c2, _ = find_orbit(ages, tuple(fm), ttl, 5, limit=500)
                    if c2 is None:
                        continue
                    k = base & ~alive_origins(c2, n)
                    if k:
                        killed_by[x] = k
                for x, kx in killed_by.items():
                    for y in bits(kx):
                        if y == x:
                            continue
                        one_way += 1
                        if y > x and y in killed_by and (killed_by[y] & (1 << x)):
                            mutual += 1
                            songs_m.add(sid)
            cyc, _ = find_orbit(ages, act, ttl, 5, limit=500)
            if cyc:
                base = alive_origins(cyc, n)
                a0, f0 = cyc[0]
                killed_by = {}
                for x in bits(base):
                    if not f0[x]:
                        continue
                    fm = list(f0)
                    fm[x] = 0
                    c2, _ = find_orbit(a0, tuple(fm), ttl, 5, limit=500)
                    k = base & ~alive_origins(c2, n)
                    if k:
                        killed_by[x] = k
                for x, kx in killed_by.items():
                    for y in bits(kx):
                        if y > x and y in killed_by and (killed_by[y] & (1 << x)):
                            attractor_mutual += 1
        print(f"  ttl={ttl}: states={total_states}, one_way={one_way}, mutual={mutual} ({len(songs_m)} songs), attractor_mutual={attractor_mutual}")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--repo", required=True, help="Path to triangle-principle repository root")
    args = parser.parse_args()
    sys.path.insert(0, str(Path(args.repo).resolve()))
    from score import SONGS, play

    enc4 = encode_songs(SONGS, play, 4)
    enc8 = encode_songs(SONGS, play, 8)
    run_scan(enc4, 4)
    run_scan(enc8, 8)
    run_retime(enc4)
    run_mutual(enc4)


if __name__ == "__main__":
    main()
