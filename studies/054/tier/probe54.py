"""Frozen one-step interventions. Probe an observed scene and a separately staged loaf."""
import csv,pickle,sys
from pathlib import Path
import mind54
from live import sense
from food import probe
from madang.world import World
from examples.track1_wrapper import Track1Mind

def check(path,skip=0,young=False):
    arm,seed,t=path.stem.split('-')
    with path.open('rb') as f:snapshot,state,rng,ready=pickle.load(f)
    w=World.from_snapshot(snapshot)
    b=w.beings['guest']
    try:
        if skip:
            m=Track1Mind(mind54.Engine(arm if arm!='random' else 'pin'))
            m.restore(state)
            for _ in range(skip):
                act=m.act(sense(w,b))
                if arm=='random':
                    rng=mind54.advance(rng)
                    act=mind54.MOVES[rng>>30].copy()
                w.step({'guest':act})
            state=m.state()
        for placed in (False,True):
            if placed and (ready or b.sleep):continue
            if young and not placed:continue
            values=[]
            def decide(h,body):
                m=Track1Mind(mind54.Engine(arm if arm!='random' else 'pin'))
                m.restore(state)
                obs=sense(h,body)
                sig=m.number(obs)
                x,tie,stats=m.engine.decision(obs,sig)
                values.append((mind54.quantize(obs),x,stats[1],stats[2],tie))
                return mind54.MOVES[(mind54.advance(rng)>>30) if arm=='random' else stats[0]-1].copy()
            info=probe(w,b,decide,placed)
            p,q=values
            assert p[-1]==q[-1]
            if not placed and ready:assert info['usable_present']
            yield dict(arm=arm,seed=seed,offset=skip,ready=int(ready),sleep=b.sleep,**info,q_diff=int(p[0]!=q[0]),
                     mask_diff=int(p[1]!=q[1]),vote_diff=int(p[2:4]!=q[2:4]) if arm!='random' else 0,
                     tie=p[-1]+1)
    finally:w.close()


def records(path):
    arm,seed,t=path.stem.split('-')
    data=list(check(path))
    if data[0]['ready'] and not data[0]['eat_present']:
        with open(f'raw/{arm}-{seed}.csv') as f:
            when=next((int(r['t']) for r in csv.DictReader(f) if r['food']),None)
        if when and 0<when-int(t)<=32:
            extra=list(check(path,when-int(t)))
            assert extra[0]['eat_present']
            data.extend(extra)
    return data

if __name__=='__main__':
    from concurrent.futures import ProcessPoolExecutor
    paths=sorted(Path('raw').glob('*.pkl')) if len(sys.argv)==1 else list(map(Path,sys.argv[1:]))
    with open('causal_probe.csv' if len(sys.argv)==1 else '/tmp/testprobe54','w') as f, ProcessPoolExecutor(3) as pool:
        out=None
        for batch in pool.map(records,paths):
            for row in batch:
                if not out:
                    out=csv.DictWriter(f,fieldnames=row.keys(),lineterminator='\n')
                    out.writeheader()
                out.writerow(row);f.flush()
