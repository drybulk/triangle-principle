"""Verify a closed two-edge activity subsystem on the original trajectory."""

from scan import *


def check(rate):
    for j, t, v, L, s in frames(SONGS[29], 3, rate):
        if L:
            last = s
    base, _ = orbit(last, 3)
    d, e, c = map(v.index, ["dd", "ee", "cc"])
    assert len(base) == 2
    for phase, (g, f) in enumerate(base):
        # There are no other parents of dd, ee or cc.
        for node, parents in [(d, [e]), (e, [d]), (c, [d, e])]:
            assert {i for i, row in enumerate(g) if row >> node & 1} == set(parents)
        assert not (f[d] >> e & 1 or f[e] >> d & 1)
        assert (f[d] >> c & 1) + (f[e] >> c & 1) == 1
        src = d if f[d] >> c & 1 else e
        q = list(f)
        q[src] &= ~(1 << c)
        alt, h = orbit((g, tuple(q)), 3)
        assert alt and all(
            a == g and not (b[d] >> c & 1 or b[e] >> c & 1) for a, b in alt
        )
        print(
            rate,
            phase,
            "removed",
            v[src],
            "to cc; recurrent activity counts",
            [size(p) for a, p in alt],
        )


if __name__ == "__main__":
    check(4)
    check(8)
