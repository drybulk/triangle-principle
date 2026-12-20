"""Independent set implementation. Compare both modes and five feedback conditions."""
import csv
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from itertools import product
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play

FEEDBACK = ('base', 'ignite', 'suppress', 'active_only', 'protect')
FIELDS = 'tc onset period gmin gmax fmin fmax gperiod fperiod wperiod'.split()


def step(age, active, incoming, k, rule, mode, feedback):
    """Return new age, new F, and all valid ordered triples before feedback."""
    if rule not in (3,5,6) or k < 1 or mode not in ('active','both') or feedback not in FEEDBACK:
        raise ValueError((k, rule, mode, feedback))
    outgoing = defaultdict(set)
    for b,c in age:
        outgoing[b].add(c)
    first, second, fire, w = set(), set(), set(incoming), set()
    for a,b in age:
        left = (a,b) in active
        if rule == 5 and not left:
            continue
        for c in outgoing[b]:
            if a == c:
                continue
            right = (b,c) in active
            if rule == 3 and left == right or rule == 6 and not right:
                continue
            first.add((a,b))
            second.add((b,c))
            fire.add((a,c))
            w.add((a,b,c))
    used = first | second
    if feedback == 'ignite':
        fire.update(second - active)
    if feedback == 'active_only':
        fire.difference_update(used & active)
    if feedback in ('suppress','protect'):
        fire.difference_update(used)
        if feedback == 'protect':
            fire.update(incoming)
    reset = fire | used if mode == 'both' else fire
    following = {e:v-1 for e,v in age.items() if v > 1}
    following.update(dict.fromkeys(reset,k))
    return following, fire, w


def closure_size(observed):
    graph = defaultdict(set)
    for a,b in observed:
        graph[a].add(b)
    size = 0
    for a in list(graph):
        seen = {a}
        todo = [a]
        while todo:
            new = graph[todo.pop()] - seen
            seen.update(new)
            todo.extend(new)
        size += len(seen)-1
    return size


def period(seq):
    n = len(seq)
    return next(d for d in range(1,n+1) if n%d==0 and seq[d:]==seq[:-d])


def score_cycle(cfg):
    rate,rule,k,mode,feedback,song = cfg
    age, f, obs = {}, set(), set()
    for _,_,incoming in play(next(s for s in SONGS if s['id']==song),rate):
        obs.update(incoming)
        age,f,_ = step(age,f,incoming,k,rule,mode,feedback)
    seen, path = {}, []
    while True:
        key = frozenset(age.items()), frozenset(f)
        if key in seen:
            start = seen[key]
            return closure_size(obs), start, path[start:]
        if len(path) >= 10000:
            raise RuntimeError(cfg)
        seen[key] = len(path)
        new, active, w = step(age,f,(),k,rule,mode,feedback)
        path.append((age,f,w))
        age, f = new, active


def trial(cfg):
    tc,start,cycle = score_cycle(cfg)
    g, f, w = zip(*cycle)
    gs, fs = list(map(len,g)), list(map(len,f))
    return (tc,start,len(cycle),min(gs),max(gs),min(fs),max(fs),
            period(tuple(map(frozenset,g))),period(f),period(w))


def samples():
    # Stratify by rate, rule, mode, feedback. Include controls and longer W orbits.
    for rate,r,m,fb in product((4,8),(3,5,6),('active','both'),FEEDBACK):
        yield (rate,r,3*rate//4,m,fb,60)
    yield (8,3,6,'active','base',55)
    yield (4,3,4,'both','suppress',36)
    yield (4,3,6,'active','suppress',6)
    yield (4,5,8,'active','suppress',22)
    yield (4,6,6,'active','protect',22)
    yield (4,3,3,'active','active_only',11)
    yield (4,3,5,'active','protect',1)
    for fb in FEEDBACK:
        yield (4,5,5,'both',fb,60)


def check():
    selected = sorted(set(samples()))
    with (HERE/'results.csv').open() as src:
        expected = {}
        for row in csv.DictReader(src):
            cfg = (int(row['rate']), int(row['rule']), int(row['k']),
                   row['mode'], row['feedback'], int(row['song']))
            if cfg not in selected:
                continue
            if cfg in expected:
                raise ValueError(f'duplicate {cfg}')
            expected[cfg] = tuple(int(row[key]) for key in FIELDS)
    with ProcessPoolExecutor(max_workers=4) as pool:
        for cfg,actual in zip(selected,pool.map(trial,selected)):
            if actual != expected[cfg]:
                raise AssertionError((cfg,actual,expected[cfg]))
    print(f"Matched {len(selected)} runs on {', '.join(FIELDS)}.")


if __name__ == '__main__':
    check()
