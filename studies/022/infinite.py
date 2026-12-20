"""Exact comparison at every score tick; deterministic transitions reused per piece."""

import argparse
import csv
from concurrent.futures import ProcessPoolExecutor
from importlib import import_module
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play
from g3 import step as g3_step

step = import_module("studies.022.ttl").step

local_step = import_module("studies.021.local").step


def compare(song):
    results = []
    for rule in range(1, 8):
        cache = {}
        for rate in (4, 8):
            g = f = frozenset()
            fresh = 0
            for tick, row, observations in play(song, rate):
                obs = frozenset(observations)
                key = g, f, obs
                if key not in cache:
                    expected = local_step(g, f, obs, rule)
                    new_age, new_f = step(dict.fromkeys(g), f, obs, ttl=None, rule=rule)
                    actual = frozenset(new_age), frozenset(new_f)
                    if actual != expected or any(
                        t is not None for t in new_age.values()
                    ):
                        raise AssertionError((song["id"], rate, rule, tick, row))
                    if rule == 5 and g3_step(g, f, obs) != actual:
                        raise AssertionError(("G3", song["id"], rate, tick, row))
                    cache[key] = actual
                    fresh += 1
                g, f = cache[key]
            results.append([song["id"], rate, rule, tick, fresh, len(g), len(f)])
    return results


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--workers", type=int, default=6)
    args = parser.parse_args()
    with ProcessPoolExecutor(max_workers=args.workers) as pool:
        with (HERE / "infinite.csv").open("w", newline="") as out:
            writer = csv.writer(out, lineterminator="\n")
            writer.writerow("song rate rule ticks distinct_new final_g final_f".split())
            totals = {4: 0, 8: 0}
            for rows in pool.map(compare, SONGS):
                writer.writerows(rows)
                out.flush()
                for _, rate, _, ticks, *_ in rows:
                    totals[rate] += ticks
            print("Compared rule-ticks:", totals)


if __name__ == "__main__":
    main()
