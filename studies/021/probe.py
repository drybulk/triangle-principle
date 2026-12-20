"""Perturb the recurring state once. Compare offset-aligned cycles and their sets."""

from scan import *
import math


def source_mask(f):
    return sum(1 << i for i, row in enumerate(f) if row)


def run_probe(args):
    r, rate = args
    with (HERE / f"probe-{rate}-{r}.csv").open("w") as o:
        w = csv.writer(o, lineterminator="\n")
        w.writerow(
            "song phase sources same_orbit store_changed temporal changed_else lost mutual_loss mutual_change maxperiod collapse all_before local_mutual".split()
        )
        for d in SONGS:
            for j, t, v, L, s in frames(d, r, rate):
                if L:
                    last = s
            ref, _ = orbit(last, r)
            if not ref:
                continue
            for i, (g, f) in enumerate(ref):
                on = source_mask(f)
                p = len(ref)
                same = more = shift = elsewhere = lost = mx = collapse = prior = 0
                extinction = set()
                influence = set()
                local = set()
                for x in bits(on):
                    ff = f[:x] + (0,) + f[x + 1 :]
                    alt, h = orbit((g, ff), r)
                    if not alt:
                        raise RuntimeError((r, rate, d["id"], i, x))
                    q = len(alt)
                    mx = max(mx, q)
                    same += set(alt) == set(ref)
                    more += alt[0][0] != g
                    diff = 0
                    live = 0
                    for k in range(math.lcm(p, q)):
                        a, b = ref[(i + h + k) % p][1], alt[k % q][1]
                        live |= source_mask(b)
                        diff |= sum(1 << j for j in bits(on) if a[j] != b[j])
                    other = diff & ~(1 << x)
                    nowhere = on & ~live & ~(1 << x)
                    if not live:
                        collapse += 1
                        q0 = (g, ff)
                        for _ in range(h):
                            if q0[0] == q0[1]:
                                prior += 1
                                break
                            q0 = advance(q0, r)
                    shift += bool(diff)
                    elsewhere += bool(other)
                    lost += bool(nowhere)
                    for y in bits(nowhere if live else 0):
                        extinction.add((x, y))
                    for y in bits(other):
                        influence.add((x, y))
                    if live and alt[0][0] == g:
                        for y in bits(other):
                            local.add((x, y))

                def mutual(pairs):
                    return sum(x < y and (y, x) in pairs for x, y in pairs)

                w.writerow(
                    [
                        d["id"],
                        i,
                        on.bit_count(),
                        same,
                        more,
                        shift,
                        elsewhere,
                        lost,
                        mutual(extinction),
                        mutual(influence),
                        mx,
                        collapse,
                        prior,
                        mutual(local),
                    ]
                )


if __name__ == "__main__":
    with ProcessPoolExecutor(max_workers=6) as pool:
        list(
            pool.map(run_probe, [(r, k) for k in [4, 8] for r in [1, 2, 3, 5, 6, 7, 4]])
        )
