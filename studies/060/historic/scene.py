"""Restore real 054 encounter scenes. Neither foods nor interventions enter state."""
import csv
import pickle
from pathlib import Path
from itertools import islice

from live import sense
from mind54 import MOVES, quantize
from food import _empty
from madang.world import World
from examples.track1_wrapper import body_signal, felt

raw = Path('../../054/tier/raw')

def mask(obs, prev):
    sig = body_signal(felt(prev['body']), obs['body'], 1)
    x = 32 if sig > 0 else 64 if sig < 0 else 0
    for i, (a, b) in enumerate(zip(quantize(prev), quantize(obs))):
        if a != b:
            x |= 1 << (7+2*i+int(b<a))
    return x, sig

def probe(tape, t):
    # t is the signal. Command is executed on t-1.
    first, src = max((int(p.stem.split('-')[-1]), p)
                     for p in raw.glob(tape+'-*.pkl') if int(p.stem.split('-')[-1]) <= t-2)
    with src.open('rb') as f:
        snap, *_ = pickle.load(f)
    with (raw / (tape+'.csv')).open() as f:
        rows = list(islice(csv.DictReader(f), first, t+1))
    w = World.from_snapshot(snap)
    try:
        b = w.beings['guest']
        prev = None
        for row in rows[:-2]:
            assert w.tick == int(row['t'])
            obs = sense(w,b)
            if prev is not None:
                assert mask(obs, prev) == (int(row['mask']), float(row['sig']))
            prev = obs
            w.step({'guest':MOVES[int(row['action'])-1].copy()})
            assert abs(b.energy-float(row['afterE']))<1e-10
        assert w.tick == t-1 and rows[-2]['action']=='4' and rows[-2]['food']
        for a in range(6):
            h = w.fork()
            try:
                u = h.beings['guest']
                remove = a == 5
                if remove:
                    _empty(h,u,False)
                before = sense(h,u)
                x0, s0 = mask(before,prev)
                if not remove:
                    assert (x0,s0)==(int(rows[-2]['mask']),float(rows[-2]['sig']))
                act = min(a,4)
                event = h.step({'guest':MOVES[act-1].copy() if act else {}})
                eat = sum(e['event']=='eat' for e in event)
                x1,s1 = mask(sense(h,u),before)
                if a==4:
                    assert (x1,s1)==(int(rows[-1]['mask']),float(rows[-1]['sig']))
                    assert eat and abs(u.energy-float(rows[-2]['afterE']))<1e-10
                yield tape,first,t-1,act,int(remove),x0,rows[-2]['tie'],eat,s1,x1
            finally:
                h.close()
    finally:
        w.close()

with open('../../059/cross.csv') as f:
    trials = sorted({(r['tape'],int(r['t'])) for r in csv.DictReader(f)})
assert len(trials)==5
with open('world.csv','w') as f:
    out=csv.writer(f,lineterminator='\n')
    out.writerow('tape,checkpoint,actionTick,act,removed,beforeMask,tie,eat,signal,afterMask'.split(','))
    for tape,t in trials:
        out.writerows(probe(tape,t))
