"""Reproducible Study 023 runner: 7-rule x TTL scan, refractory control, and cross-song sculpted-G transfer.

Standard library only.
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


def step_bitset(ages, active, incoming, ttl, rule, refractory=False):
    n = len(active)
    g = [0] * n
    for bkt in ages:
        for a in range(n):
            g[a] |= bkt[a]
    p = [0] * n
    hot = (
        g if (rule & 5) == 5
        else active if (rule & 4)
        else [g[a] ^ active[a] for a in range(n)] if (rule & 1)
        else None
    )
    cold = active if (rule & 2) else None
    for a, act in enumerate(active):
        row = 0
        if hot is not None:
            for b in bits(act):
                row |= hot[b]
        if cold is not None:
            for b in bits(g[a] ^ act):
                row |= cold[b]
        p[a] = row & ~(1 << a)
    if refractory:
        for a in range(n):
            p[a] &= ~active[a]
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


def find_orbit(ages, act, ttl, rule, refractory=False, limit=1000):
    seen = {}
    path = []
    s = (ages, act)
    while s not in seen and len(path) < limit:
        seen[s] = len(path)
        path.append(s)
        s = step_bitset(s[0], s[1], (), ttl, rule, refractory=refractory)
    return path[seen[s]:] if s in seen else None


def remap_state(ages, act, v_old, ids_new, n_new, ttl):
    new_bkts = [[0] * n_new for _ in range(ttl)]
    new_act = [0] * n_new
    for a_old, name_a in enumerate(v_old):
        a_new = ids_new[name_a]
        for r in range(ttl):
            for b_old in bits(ages[r][a_old]):
                new_bkts[r][a_new] |= 1 << ids_new[v_old[b_old]]
        for b_old in bits(act[a_old]):
            new_act[a_new] |= 1 << ids_new[v_old[b_old]]
    return tuple(tuple(row) for row in new_bkts), tuple(new_act)


def run_seven_rules(songs, play_fn):
    print("[SCAN-7] All 7 rules x TTL (rate=4, 60 songs)")
    enc = []
    for song in songs:
        v = sorted(set(itertools.chain.from_iterable(song["seq"])) - {"rest"})
        ids = {x: i for i, x in enumerate(v)}
        rows = [(t, r, tuple(sorted((ids[x], ids[y]) for x, y in inc))) for t, r, inc in play_fn(song, rate=4)]
        enc.append((song["id"], len(v), rows))
    for rule in range(1, 8):
        print(f"  Rule {rule}:")
        for ttl in (2, 3, 4, 5, 6, 8):
            periods = Counter()
            alive = 0
            for sid, n, rows in enc:
                ages = tuple((0,) * n for _ in range(ttl))
                act = (0,) * n
                for _, _, e in rows:
                    ages, act = step_bitset(ages, act, e, ttl, rule)
                cyc = find_orbit(ages, act, ttl, rule)
                if cyc is None:
                    periods["timeout"] += 1
                    alive += 1
                elif edge_count(stored_of(cyc[0][0])) > 0:
                    alive += 1
                    periods[len(cyc)] += 1
                else:
                    periods["dead"] += 1
            print(f"    ttl={ttl}: alive={alive:2d}/60 periods={dict(sorted((str(k), v) for k, v in periods.items()))}")


def run_cross_song(songs, play_fn):
    print("\n[CROSS-SONG] Sculpted G transfer Song i -> Song i+1 (rate=4)")
    for rule, ttl in [(5, 6), (3, 4)]:
        tested = flip = end_diff = 0
        persisted_songs = set()
        for i in range(60):
            s1, s2 = songs[i], songs[(i + 1) % 60]
            v1 = sorted(set(itertools.chain.from_iterable(s1["seq"])) - {"rest"})
            vu = sorted(set(v1) | (set(itertools.chain.from_iterable(s2["seq"])) - {"rest"}))
            ids1 = {x: k for k, x in enumerate(v1)}
            idsu = {x: k for k, x in enumerate(vu)}
            n1, nu = len(v1), len(vu)
            r1 = [(t, r, tuple(sorted((ids1[x], ids1[y]) for x, y in inc))) for t, r, inc in play_fn(s1, rate=4)]
            r2 = [(t, r, tuple(sorted((idsu[x], idsu[y]) for x, y in inc))) for t, r, inc in play_fn(s2, rate=4)]

            ages = tuple((0,) * n1 for _ in range(ttl))
            act = (0,) * n1
            hist = []
            for t, r, e in r1:
                hist.append((ages, act))
                ages, act = step_bitset(ages, act, e, ttl, rule)
            base_cyc = find_orbit(ages, act, ttl, rule)
            if not base_cyc:
                continue
            base_g = stored_of(base_cyc[0][0])
            if edge_count(base_g) == 0:
                continue

            b2a, b2f = remap_state(base_cyc[0][0], base_cyc[0][1], v1, idsu, nu, ttl)
            for _, _, e2 in r2:
                b2a, b2f = step_bitset(b2a, b2f, e2, ttl, rule)
            b2_cyc = find_orbit(b2a, b2f, ttl, rule)
            b2_end = frozenset(stored_of(c[0]) for c in b2_cyc) if b2_cyc else None
            b2_alive = any(edge_count(g) > 0 for g in b2_end) if b2_end else False

            seen_dg = set()
            for idx, (t, r, e) in enumerate(r1):
                if not e or idx + 1 >= len(r1) or r1[idx + 1][1] != 0:
                    continue
                a, f = hist[idx]
                a, f = step_bitset(a, f, (), ttl, rule)
                a, f = step_bitset(a, f, e, ttl, rule)
                for j in range(idx + 2, len(r1)):
                    a, f = step_bitset(a, f, r1[j][2], ttl, rule)
                dc = find_orbit(a, f, ttl, rule)
                if not dc:
                    continue
                dg = stored_of(dc[0][0])
                if edge_count(dg) == 0 or dg == base_g or dg in seen_dg:
                    continue
                seen_dg.add(dg)
                tested += 1
                d2a, d2f = remap_state(dc[0][0], dc[0][1], v1, idsu, nu, ttl)
                for _, _, e2 in r2:
                    d2a, d2f = step_bitset(d2a, d2f, e2, ttl, rule)
                d2_cyc = find_orbit(d2a, d2f, ttl, rule)
                d2_end = frozenset(stored_of(c[0]) for c in d2_cyc) if d2_cyc else None
                d2_alive = any(edge_count(g) > 0 for g in d2_end) if d2_end else False
                if d2_alive != b2_alive:
                    flip += 1
                    persisted_songs.add(s1["id"])
                elif d2_alive and d2_end != b2_end:
                    end_diff += 1
                    persisted_songs.add(s1["id"])
        print(f"  rule={rule}, ttl={ttl}: distinct_diffs={tested}, flip={flip}, end_G_diff={end_diff}, songs={len(persisted_songs)}/60")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--repo", required=True)
    args = parser.parse_args()
    sys.path.insert(0, str(Path(args.repo).resolve()))
    from score import SONGS, play

    run_seven_rules(SONGS, play)
    run_cross_song(SONGS, play)


if __name__ == "__main__":
    main()
