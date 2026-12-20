"""Count how many different delays converge to the same recurrent set."""

from scan import *
from collections import Counter


def check(rate):
    delays = {}
    for r in csv.DictReader((HERE / f"time-{rate}-3.csv").open()):
        if r["quietOrbit"] == "1" and r["quietG"] == "0":
            delays.setdefault(int(r["song"]), set()).add(int(r["tick"]))
    with (HERE / f"classes-{rate}.csv").open("w") as o:
        w = csv.writer(o, lineterminator="\n")
        w.writerow("song tick group size".split())
        for d in SONGS:
            R = list(frames(d, 3, rate))
            states = {}
            groups = {}
            for i, (j, t, v, L, s) in enumerate(R):
                if j not in delays.get(d["id"], ()):
                    continue
                prev = R[i - 1][4] if i else ((0,) * len(v),) * 2
                alt = advance(advance(prev, 3), 3, L)
                for _, _, _, M, _ in R[i + 2 :]:
                    alt = advance(alt, 3, M)
                cycle, _ = orbit(alt, 3)
                key = frozenset(cycle)
                groups[j] = states.setdefault(key, len(states) + 1)
            n = Counter(groups.values())
            for j, c in groups.items():
                w.writerow([d["id"], j, c, n[c]])
    rows = list(csv.DictReader((HERE / f"classes-{rate}.csv").open()))
    print(
        rate,
        "cases",
        len(rows),
        "groups",
        len({(r["song"], r["group"]) for r in rows}),
        "unique",
        sum(r["size"] == "1" for r in rows),
    )


if __name__ == "__main__":
    with ProcessPoolExecutor(max_workers=2) as pool:
        list(pool.map(check, [4, 8]))
