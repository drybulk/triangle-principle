"""Independent named-triple implementation. No dependence on bit masks."""
import csv
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from itertools import product
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play
from importlib import import_module
previous = import_module('studies.025.reference25')
FIELDS = previous.FIELDS
FEEDBACK = ('ignite', 'suppress', 'protect')


def step(age, active, incoming, k, rule, mode, feedback):
    """Use the same frozen graph for every novelty check, including duplicate paths."""
    if rule not in (3, 5, 6) or mode not in ('active', 'both') or k < 1 or feedback not in FEEDBACK:
        raise ValueError((rule, mode, k, feedback))
    outgoing = defaultdict(set)
    for b,c in age:
        outgoing[b].add(c)
    paths = set()
    for a,b in age:
        first = (a,b) in active
        if rule == 5 and not first:
            continue
        for c in outgoing[b]:
            if c == a:
                continue
            second = (b,c) in active
            if (rule == 6 and not second) or (rule == 3 and first == second):
                continue
            paths.add((a,b,c))
    incoming = set(incoming)
    fire = incoming | {(a,c) for a,b,c in paths}
    new = {(a,b,c) for a,b,c in paths if (a,c) not in age}
    if feedback == 'ignite':
        fire |= {(b,c) for a,b,c in new} - active
    else:
        fire -= {e for a,b,c in new for e in ((a,b),(b,c))}
        if feedback == 'protect':
            fire |= incoming
    renew = fire if mode == 'active' else fire | {e for a,b,c in paths for e in ((a,b),(b,c))}
    result = {e:t-1 for e,t in age.items() if t > 1}
    result.update(dict.fromkeys(renew,k))
    return result, fire, paths


def score_cycle(cfg):
    rate,rule,k,mode,fb,song = cfg
    music = next(s for s in SONGS if s['id']==song)
    age,f,observed = {},set(),set()
    for _,_,incoming in play(music,rate):
        observed |= incoming
        age,f,_ = step(age,f,incoming,k,rule,mode,fb)
    seen,path = {},[]
    while True:
        key = frozenset(age.items()),frozenset(f)
        if key in seen:
            j = seen[key]
            return previous.closure_size(observed), j, path[j:]
        if len(path) >= 10000:
            raise RuntimeError(cfg)
        seen[key] = len(path)
        g,h,w = step(age,f,(),k,rule,mode,fb)
        path.append((age,f,w))
        age,f = g,h


def trial(cfg):
    tc,onset,cycle = score_cycle(cfg)
    g,f,w = zip(*cycle)
    gs,fs = list(map(len,g)),list(map(len,f))
    gp = previous.period(tuple(map(frozenset,g)))
    if gp == 1:
        # A closed orbit cannot be a novelty trigger. Pure rule must match
        # the original F/G even with no deletion and no premise feedback.
        for i,(a,h,paths) in enumerate(cycle):
            assert all((x,z) in a for x,_,z in paths)
            assert {(x,z) for x,_,z in paths} == f[(i+1)%len(cycle)]
    return (tc,onset,len(cycle),min(gs),max(gs),min(fs),max(fs),
            gp,previous.period(f),previous.period(w))


def samples():
    for rate,r,mode,fb in product((4,8),(3,5,6),('active','both'),FEEDBACK):
        yield (rate,r,3*rate//4,mode,fb,60)
    for fb in FEEDBACK:
        for k in (10,12):
            yield (8,3,k,'both',fb,12)
        for k in (6,8):
            yield (4,5,k,'active',fb,38)
        yield (8,3,6,'active',fb,55)
        yield (4,5,5,'both',fb,60)


    yield (4,3,6,'active','suppress',1)
    yield (4,3,3,'active','protect',3)


def check():
    selected = set(samples())
    expected = {}
    with (HERE/'results.csv').open() as src:
        for row in csv.DictReader(src):
            if row['feedback'] not in FEEDBACK:
                continue
            cfg = (int(row['rate']),int(row['rule']),int(row['k']),
                   row['mode'],row['feedback'],int(row['song']))
            if row['gperiod']=='1' and int(row['wperiod'])>=3:
                selected.add(cfg)
            if cfg not in selected:
                continue
            if cfg in expected:
                raise ValueError(f'duplicate {cfg}')
            expected[cfg] = tuple(int(row[key]) for key in FIELDS)
    selected = sorted(selected)
    with ProcessPoolExecutor(max_workers=4) as pool:
        for cfg,actual in zip(selected,pool.map(trial,selected)):
            if actual != expected[cfg]:
                raise AssertionError((cfg,actual,expected[cfg]))
    print(f"Matched {len(selected)} runs on {', '.join(FIELDS)}.")


if __name__ == '__main__':
    check()
