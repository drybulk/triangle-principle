"""Independent timing audit: storage is the union of the last k activity sets.

Only observation timing is perturbed. No activity is forcibly removed. In this
setting a k-frame history suffices for the exact stored graph and remaining TTL.
"""
from concurrent.futures import ProcessPoolExecutor
from functools import lru_cache
from importlib import import_module
import csv
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play

advance = import_module("studies.021.scan").advance
CONDITIONS = ((5, 5), (5, 6), (3, 3), (3, 4))
HEADER = ("rule ttl song row tick baseline_alive delayed_alive flip "
          "different_G different_F different_state different_phase "
          "baseline_period delayed_period").split()


def storage(history):
    rows = list(history[0])
    for frame in history[1:]:
        for i, row in enumerate(frame):
            rows[i] |= row
    return tuple(rows)


def exact(history):
    # Activity now and latest appearance of each edge, in descending TTL order.
    covered = [0] * len(history[0])
    layers = []
    for frame in history:
        layers.append(tuple(x & ~y for x, y in zip(frame, covered)))
        for i, row in enumerate(frame):
            covered[i] |= row
    return history[0], tuple(layers)


def audit(args):
    rule, k, song = args
    names = sorted({x for row in song['seq'] for x in row} - {'rest'})
    ids = {label: i for i, label in enumerate(names)}
    score = [(row, tuple(sorted((ids[a], ids[b]) for a, b in L)))
             for _, row, L in play(song, rate=4)]

    @lru_cache(maxsize=4096)
    def step(history, obs):
        # The G returned by study 21 accumulates permanently. Discard it here.
        active = advance((storage(history), history[0]), rule, obs)[1]
        return (active,) + history[:-1]

    @lru_cache(maxsize=512)
    def cycle(history):
        seen = {}
        path = []
        while history not in seen:
            seen[history] = len(path)
            path.append(history)
            history = step(history, ())
        start = seen[history]
        loop = path[start:]
        g = frozenset(storage(x) for x in loop)
        f = frozenset(x[0] for x in loop)
        states = frozenset(exact(x) for x in loop)
        assert len(states) == len(loop)
        # Align at a sufficiently late, fixed offset modulo the period.
        offset = exact(loop[-start % len(loop)])
        return int(any(any(x) for x in g)), g, f, states, offset

    normal = [((0,) * len(names),) * k]
    for _, obs in score:
        normal.append(step(normal[-1], obs))
    a, g, f, states, phase = cycle(normal[-1])
    records = []
    for i, (row, obs) in enumerate(score[:-1]):
        if not obs or score[i + 1][0]:
            continue
        h = step(step(normal[i], ()), obs)
        j = i + 2
        while j < len(score) and h != normal[j]:
            h = step(h, score[j][1])
            j += 1
        b, hg, hf, hs, hp = cycle(normal[-1] if h == normal[j] else h)
        records.append([rule, k, song['id'], row, i + 1, a, b,
                        int(a != b), int(g != hg), int(f != hf),
                        int(states != hs), int(states == hs and phase != hp),
                        len(states), len(hs)])
    step.cache_clear()
    cycle.cache_clear()
    return records


def main():
    jobs = [(r, k, song) for r, k in CONDITIONS for song in SONGS]
    with ProcessPoolExecutor(max_workers=4) as pool:
        records = [row for rows in pool.map(audit, jobs) for row in rows]
    with (HERE / "retime.csv").open("w", newline="", encoding="utf8") as out:
        w = csv.writer(out, lineterminator="\n")
        w.writerow(HEADER)
        w.writerows(records)
    for r, k in CONDITIONS:
        R = [x for x in records if x[:2] == [r, k]]
        print("rule ttl n flip both_alive_G same_G_diff_F songs_G age_only phase_only",
              r, k, len(R), sum(x[7] for x in R),
              sum(x[5] and x[6] and x[8] for x in R),
              sum(not x[8] and x[9] for x in R),
              len({x[2] for x in R if x[8]}),
              sum(x[10] and not x[8] and not x[9] for x in R),
              sum(x[11] for x in R))


if __name__ == '__main__':
    main()
