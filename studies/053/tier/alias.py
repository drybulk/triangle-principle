"""Compare the complete state at exposed moments with awake, unexposed moments."""
import csv
from collections import Counter
from tri52 import Probe
import numpy as np

class Obs(dict):
    elapsed=1

def states(a):
    p=Probe()
    p.policy=a.encode()
    with open(f'raw/{a}-4.csv') as f:
        for r in csv.DictReader(f):
            before=p.state()
            result=p.act(Obs(hearing=[int(r['hearing'])],body=[np.float32(r['speed'])]))
            if not r['sleep']:
                assert result['move'][1]==float(r['turn'])
                yield int(r['t']),r['bend']=='eat',p.state(),(before,p.speed,p.sound),result['move'][1]

with open('alias.csv','w') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow('arm,seed,t,left,awake_unexposed_same_after,same_before_and_input,prior_example_t'.split(','))
    for a in ('cueConfirm','absentConfirm'):
        selected=[x for x in states(a) if x[1]]
        for_time={x[0]:[] for x in selected}
        for_pre=Counter()
        for t,ok,after,before,left in states(a):
            if ok:continue
            for key,_,post,pre,move in selected:
                if post==after:
                    assert left==move
                    for_time[key].append(t)
                if pre==before:for_pre[key]+=1
        for t,ok,post,pre,move in selected:
            prev=[j for j in for_time[t] if j<t]
            w.writerow([a,4,t,move,len(for_time[t]),for_pre[t],prev[-1] if prev else ''])
