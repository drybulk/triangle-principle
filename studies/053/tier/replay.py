"""Reapply Track1Mind to exactly the channels used by Probe and body_signal."""
import csv, json, random, sys, hashlib
from pathlib import Path
from time import perf_counter_ns
import numpy as np
from examples.track1_wrapper import Track1Mind
from tri52 import Probe

class Obs(dict):
    away=0
    elapsed=1

class Receiver(Probe):
    def act(self,obs,signal):
        return super().act(obs)

def run(path,writer,limit):
    arm,seed=path.stem.split('-')
    graph=arm!='random'
    if graph:
        pure=Probe()
        off,on=[Track1Mind(Receiver(),signal_enabled=x) for x in (False,True)]
        pure.policy=off.engine.policy=on.engine.policy=arm.encode()
        assert len(pure.state())==2882
        gate='pending'
        if not limit:
            test=json.loads(Path(arm[0].upper()+arm[1:]+'.json').read_text())
            assert test['ok'] and sum(v['ok'] for k,v in test.items() if k!='ok')==9
            gate='9/9'
    else:
        rng=random.Random(53000+int(seed))
    times=[]
    with path.open() as f, path.with_suffix('.txt').open('w') as out:
        for j,row in enumerate(csv.DictReader(f)):
            assert j==int(row['t'])
            body=np.zeros(15,dtype=np.float32)
            body[0]=row['speed']
            body[11:14]=float(row['energy']),float(row['fatigue']),bool(row['sleep'])
            sound=int(row['hearing'])
            obs=Obs(body=body,hearing=[sound])
            if j==0:obs.elapsed=None
            if graph:
                start=perf_counter_ns()
                a=pure.act(obs)
                times.append(perf_counter_ns()-start)
                assert off.act(obs)==a==on.act(obs)
                assert pure.state()==off.engine.state()==on.engine.state()
                assert pure.sound==sound//16
            else:
                start=perf_counter_ns()
                a={'move':[.5,rng.choice([-.5,0,.5])]}
                times.append(perf_counter_ns()-start)
            assert a['move']==[float(row['move']),float(row['turn'])]
            print(sound//16,17+max(0,min(8,round(2*float(body[0]))+4)),*(row[k] for k in 'drop up G F C I L confirm'.split()),file=out)
            if j+1 in (12000,36000,limit):
                med,high=np.percentile(times,[50,99])/1e6
                writer.writerow([arm,seed,j+1,round(med,6),round(high,6),gate if graph else '',int(graph) if graph else '',int(graph) if graph else '',len(on.state()) if graph else '',hashlib.sha256(path.read_bytes()).hexdigest() if j==35999 else ''])
            if limit==j+1:break
    assert len(times)==(limit or 36000)

if __name__=='__main__':
    limit=int(sys.argv[1]) if len(sys.argv)>1 else 0
    with open('/tmp/smoke53' if limit else 'timing.csv','w') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow('arm seed ticks ms_median ms_p99 check off_match on_match wrapper_bytes trace_sha256'.split())
        paths=sorted(Path('raw').glob('*.csv'))
        assert len(paths)==15
        for path in paths:run(path,w,limit)
