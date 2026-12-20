"""Set-based oracle. Group ordered triangles by conclusion before any write."""
import csv
import sys
from collections import defaultdict
from concurrent.futures import ProcessPoolExecutor
from importlib import import_module
from itertools import product
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play
previous = import_module('studies.025.reference25')
FIELDS = previous.FIELDS
FEEDBACK = ('ignite', 'suppress', 'protect')
GATES = ('all', 'single', 'multi')


def witnesses(age, active, rule):
    """Return conclusion -> unique admissible middle notes. Includes old conclusions."""
    left, right = defaultdict(list), defaultdict(list)
    for a,b in age:
        status = (a,b) in active
        if rule != 5 or status:
            left[b].append((a,status))
        if rule != 6 or status:
            right[a].append((b,status))
    via = defaultdict(set)
    for b in left.keys() & right.keys():
        for a, first in left[b]:
            for c, second in right[b]:
                if a != c and (rule != 3 or first != second):
                    via[a,c].add(b)
    return via


def step(age, active, incoming, k, rule, mode, feedback, gate):
    if (rule not in (3,5,6) or mode not in ('active','both') or k < 1
            or feedback not in FEEDBACK or gate not in GATES):
        raise ValueError((rule, mode, k, feedback, gate))
    via = witnesses(age,active,rule)
    obs = set(incoming)
    fire = obs | via.keys()
    paths = set()
    for (a,c), middles in via.items():
        selected = (a,c) not in age and (gate == 'all' or
                    (gate == 'single') == (len(middles) == 1))
        for b in middles:
            paths.add((a,b,c))
            if not selected:
                continue
            if feedback == 'ignite':
                if (b,c) not in active:
                    fire.add((b,c))
            else:
                fire.discard((a,b))
                fire.discard((b,c))
    if feedback == 'protect':
        fire |= obs
    result = {e:t-1 for e,t in age.items() if t>1}
    result.update(dict.fromkeys(fire,k))
    if mode == 'both':
        for a,b,c in paths:
            result[a,b] = result[b,c] = k
    return result, fire, paths


def score_cycle(config):
    rate, rule, k, mode, feedback, song, gate = config
    args = k,rule,mode,feedback,gate
    music = next(s for s in SONGS if s['id']==song)
    age,f,observed = {},set(),set()
    for _,_,obs in play(music,rate):
        observed.update(obs)
        age,f,_ = step(age,f,obs,*args)
    seen, path = {}, []
    while True:
        key = frozenset(age.items()), frozenset(f)
        if key in seen:
            j = seen[key]
            return previous.closure_size(observed),j,path[j:]
        if len(path) >= 10000:
            raise RuntimeError(config)
        seen[key] = len(path)
        a,h,w = step(age,f,(),*args)
        path.append((age,f,w))
        age,f = a,h


def trial(cfg):
    tc,onset,cycle = score_cycle(cfg)
    g,f,w = zip(*cycle)
    gs,fs = list(map(len,g)),list(map(len,f))
    gp = previous.period(tuple(map(frozenset,g)))
    if gp == 1:
        for i,(a,h,paths) in enumerate(cycle):
            assert all((x,z) in a for x,_,z in paths)
            assert {(x,z) for x,_,z in paths} == f[(i+1)%len(cycle)]
    return (tc,onset,len(cycle),min(gs),max(gs),min(fs),max(fs),
            gp,previous.period(f),previous.period(w))


def check():
    selected = set()
    for rate,r,mode,fb,gate in product((4,8),(3,5,6),('active','both'),FEEDBACK,GATES):
        selected.add((rate,r,3*rate//4,mode,fb,60,gate))
    for gate,fb in product(GATES, FEEDBACK):
        selected.add((4,3,5,'active',fb,38,gate))
    expected, fixed = {},set()
    with (HERE/'results.csv').open() as src:
        for row in csv.DictReader(src):
            cfg = (int(row['rate']),int(row['rule']),int(row['k']),
                   row['mode'],row['feedback'],int(row['song']),row['gate'])
            if row['gperiod']=='1' and int(row['wperiod'])>=3:
                selected.add(cfg)
                fixed.add(cfg)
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
    print(f"Matched {len(selected)} runs including {len(fixed)} fixed-G long orbits on {', '.join(FIELDS)}.")


if __name__ == '__main__':
    check()
