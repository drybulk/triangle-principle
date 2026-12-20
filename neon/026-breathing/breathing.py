"""Reproducible diagnostic for the Study 25 unresolved Use-Suppression breathing regime.

Standard library only.
Usage:
    python breathing.py --repo /path/to/triangle-principle
"""
import argparse
from pathlib import Path
import sys


def step_use_suppress(age, active, incoming, ttl, rule=3):
    g = set(age.keys())
    out = {}
    for b, c in g:
        out.setdefault(b, set()).add(c)
    conclusions = set()
    used_premises = set()
    for a, b in g:
        first = (a, b) in active
        for c in out.get(b, ()):
            if a == c:
                continue
            second = (b, c) in active
            bit = ((0, 2), (1, 4))[first][second]
            if rule & bit:
                conclusions.add((a, c))
                used_premises.add((a, b))
                used_premises.add((b, c))
    following = (conclusions - used_premises) | set(incoming)
    new_age = {e: r - 1 for e, r in age.items() if r > 1}
    for e in following:
        new_age[e] = ttl
    following &= set(new_age.keys())
    return new_age, following, len(conclusions)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--repo", required=True)
    args = parser.parse_args()
    sys.path.insert(0, str(Path(args.repo).resolve()))
    from score import SONGS, play

    song1 = SONGS[0]
    age, act = {}, set()
    for _, _, inc in play(song1, rate=4):
        age, act, _ = step_use_suppress(age, act, inc, 8, rule=3)

    seen = {}
    repeated = None
    born_counts, exp_counts, g_sizes, f_sizes = [], [], [], []
    prev_g = set(age.keys())
    state_500 = None

    for k in range(1, 1001):
        key = (frozenset(age.items()), frozenset(act))
        if key in seen and repeated is None:
            repeated = (k, k - seen[key])
        seen[key] = k
        age, act, _ = step_use_suppress(age, act, (), 8, rule=3)
        cur_g = set(age.keys())
        if k <= 300:
            born_counts.append(len(cur_g - prev_g))
            exp_counts.append(len(prev_g - cur_g))
            g_sizes.append(len(cur_g))
            f_sizes.append(len(act))
        if k == 500:
            state_500 = (dict(age), set(act))
        prev_g = cur_g

    print(f"Song 1 (XOR, rate=4, ttl=8, active, Use-Suppression):")
    print(f"  repeated within 1000 ticks: {repeated}")
    print(f"  |G| (1..300): {min(g_sizes)}..{max(g_sizes)}, |F|: {min(f_sizes)}..{max(f_sizes)}")
    print(f"  born/tick avg={sum(born_counts)/len(born_counts):.1f}, exp/tick avg={sum(exp_counts)/len(exp_counts):.1f}")

    # Localization test at t=500
    a1, f1 = dict(state_500[0]), set(state_500[1])
    a2, f2 = dict(state_500[0]), set(state_500[1])
    dropped = sorted(f2)[0]
    f2.remove(dropped)
    print(f"\nLocalization test at t=500 (dropped {dropped}):")
    for dt in range(1, 21):
        a1, f1, _ = step_use_suppress(a1, f1, (), 8, rule=3)
        a2, f2, _ = step_use_suppress(a2, f2, (), 8, rule=3)
        if dt in (1, 2, 3, 5, 10, 15, 20):
            print(f"  dt={dt:2d}: |G1^G2|={len(set(a1)^set(a2)):3d}, |F1^F2|={len(f1^f2):3d}")


if __name__ == "__main__":
    main()
