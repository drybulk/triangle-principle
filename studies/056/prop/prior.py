"""Recover actual previous counts using the common physical action prefix."""
import csv,pickle,sys
from pathlib import Path
from concurrent.futures import ProcessPoolExecutor
from madang.senses import sense_objects
from madang.world import World
tier=Path('../../054/tier')
sys.path.insert(0,str(tier.resolve()))
from mind54 import MOVES
def see(w):
    return int(sense_objects(w,w.beings['guest'])[1].sum())
def restore(a,s,t):
    with (tier/f'raw/{a}-{s}-{t}.pkl').open('rb') as f:return World.from_snapshot(pickle.load(f)[0])
def prior(s):
    def get(a):
        with (tier/f'raw/{a}-{s}.csv').open() as f:
            return [(int(r['action']),float(r['afterE'])) for r in csv.DictReader(f)]
    with open('../../055/vision/audit.csv') as f:
        ops=[r for r in csv.DictReader(f) if int(r['seed'])==s]
    start=min(int(r['t']) for r in ops)
    common=get('pin')
    w=restore('pin',s,12000)
    try:
        for t in range(12000,start-1):
            if t%1000==0: print(s,t,flush=True)
            w.step({'guest':MOVES[common[t][0]-1].copy()})
            assert w.beings['guest'].energy==common[t][1]
        prev=see(w)
    finally:w.close()
    rows=[]
    for a in sorted({r['arm'] for r in ops}):
        trace=get(a)
        assert trace[:start]==common[:start]
        hits={int(r['t']):int(r['visible']) for r in ops if r['arm']==a}
        w=restore(a,s,start)
        p=prev
        try:
            for t in range(start,max(hits)+1):
                n=see(w)
                if t in hits:
                    assert n==hits[t];rows.append([a,s,t,p])
                p=n
                w.step({'guest':MOVES[trace[t][0]-1].copy()})
                assert w.beings['guest'].energy==trace[t][1]
        finally:w.close()
    return rows
if __name__=='__main__':
    with ProcessPoolExecutor(3) as pool:
        rows=[r for g in pool.map(prior,[3,4,5]) for r in g]
    assert len(rows)==44
    with open('prior.csv','w') as f:
        writer=csv.writer(f,lineterminator='\n')
        writer.writerow(['arm','seed','t','previous'])
        writer.writerows(rows)
