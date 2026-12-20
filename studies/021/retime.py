"""Delay just the observation by one unoccupied slot, retaining total duration."""

from scan import *


def retime(args):
    rate, r = args
    with (HERE / f"time-{rate}-{r}.csv").open("w") as o:
        w = csv.writer(o, lineterminator="\n")
        w.writerow(
            "song row tick same_before after_pair firstG firstF merge endG endF quietG quietOrbit phase".split()
        )
        for d in SONGS:
            R = list(frames(d, r, rate))
            zero = (0,) * len(R[0][2])
            for i, (j, t, v, L, s) in enumerate(R[:-1]):
                if not L or R[i + 1][1]:
                    continue
                prev = R[i - 1][-1] if i else (zero, zero)
                before = int(prev[0] == s[0])
                alt = advance(advance(prev, r), r, L)
                original = R[i + 1][-1]
                post = int(alt != original)
                fg = ff = merge = 0
                for k in range(i + 1, len(R)):
                    J, _, _, M, p = R[k]
                    if k != i + 1:
                        alt = advance(alt, r, M)
                    if alt == p:
                        merge = J
                        break
                    if not fg and alt[0] != p[0]:
                        fg = J
                    if not ff and alt[1] != p[1]:
                        ff = J
                eg = ef = qg = qo = phase = 0
                if not merge:
                    eg = int(alt[0] != p[0])
                    ef = int(alt[1] != p[1])
                    other, b = orbit(alt, r)
                    base, a = orbit(p, r)
                    assert base and other
                    qg = int(base[0][0] != other[0][0])
                    qo = int(set(base) != set(other))
                    phase = int(not qo and base[0] != other[(a - b) % len(other)])
                w.writerow(
                    [d["id"], t, j, before, post, fg, ff, merge, eg, ef, qg, qo, phase]
                )


if __name__ == "__main__":
    with ProcessPoolExecutor(max_workers=7) as pool:
        list(pool.map(retime, [(k, r) for k in [4, 8] for r in [3, 1, 2, 5, 6, 7, 4]]))
