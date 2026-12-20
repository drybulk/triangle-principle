"""Study 024 cross-check. Enumerate triangle witnesses directly on named notes."""
import csv
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play


def step(age, active, incoming, k, rule, mode):
    """Synchronous update. Returns residual lives, realized activity and reads."""
    if mode not in ('active', 'read', 'both') or rule not in (3, 5, 6) or k < 1:
        raise ValueError((k, rule, mode))
    outgoing = defaultdict(list)
    for edge in age:
        outgoing[edge[0]].append(edge)

    candidates = set(incoming)
    read = set()
    for first in age:
        a, b = first
        left = first in active
        for second in outgoing[b]:
            c = second[1]
            if a == c:
                continue
            right = second in active
            if ((rule == 3 and left != right) or
                    (rule == 5 and left) or (rule == 6 and right)):
                candidates.add((a, c))
                read.add(first)
                read.add(second)

    # Determine novelty against the previous G before aging.
    refresh = {'read': read, 'active': candidates, 'both': read | candidates}[mode]
    following = {e: k for e in candidates if e not in age}
    for e, rem in age.items():
        if e in refresh:
            following[e] = k
        elif rem > 1:
            following[e] = rem - 1
    return following, candidates.intersection(following), read


def closure_size(observed):
    graph = defaultdict(set)
    for a, b in observed:
        graph[a].add(b)
    count = 0
    for a in list(graph):
        seen = {a}
        todo = [a]
        while todo:
            new = graph[todo.pop()] - seen
            seen.update(new)
            todo.extend(new)
        count += len(seen) - 1
    return count


def score_cycle(config):
    rate, rule, k, mode, song = config
    age, f, observed = {}, set(), set()
    score = next(s for s in SONGS if s['id'] == song)
    for _, _, obs in play(score, rate):
        observed.update(obs)
        age, f, _ = step(age, f, obs, k, rule, mode)
    seen, path = {}, []
    while True:
        key = frozenset(age.items()), frozenset(f)
        if key in seen:
            start = seen[key]
            cycle = path[start:]
            return closure_size(observed), start, cycle
        if len(path) >= 10000:
            raise RuntimeError(config)
        seen[key] = len(path)
        path.append((age, f))
        age, f, _ = step(age, f, (), k, rule, mode)


def trial(config):
    tc, start, cycle = score_cycle(config)
    gs, fs = zip(*[(len(g), len(f)) for g, f in cycle])
    return tc, start, len(cycle), min(gs), max(gs), min(fs), max(fs)


def check():
    import argparse
    from itertools import product
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--full', action='store_true', help='Test all 60 pieces at rate 4')
    songs = range(1,61) if parser.parse_args().full else (21, 29, 46, 55)
    configs = list(product((4,), (3,5,6), (2,3,4,5,6,8), ('active','read','both'), songs))
    configs.extend([(8,3,10,'read',19), (8,3,12,'read',19)])
    with (HERE/'pilot.csv').open() as src:
        expected = {}
        for r in csv.DictReader(src):
            cfg = int(r['rate']), int(r['rule']), int(r['k']), r['mode'], int(r['song'])
            if cfg in expected:
                raise ValueError(f'duplicate {cfg}')
            expected[cfg] = tuple(int(r[key]) for key in 'tc onset period gmin gmax fmin fmax'.split())
    with ProcessPoolExecutor(max_workers=4) as pool:
        for cfg, actual in zip(configs, pool.map(trial, configs)):
            if actual != expected[cfg]:
                raise AssertionError((cfg, actual, expected[cfg]))
    print(f'Matched {len(configs)} samples (closure, onset, full-state period, G/F ranges).')


if __name__ == '__main__':
    check()
