"""Tier 1 evaluation only. No access from the agent."""
import csv,json,sys,hashlib
from pathlib import Path
from collections import Counter,defaultdict
from statistics import mean
import numpy as np
sys.path.append(str(Path(__file__).resolve().parents[2]/'053/tier'))
from importlib.util import spec_from_file_location,module_from_spec
spec=spec_from_file_location('s53',Path(__file__).resolve().parents[2]/'053/tier/score.py')
s53=module_from_spec(spec);spec.loader.exec_module(s53)
def write(name,records):
    s53.write(Path(__file__).resolve().parent/name,records)

def rows(file):
    with open(file) as f:yield from csv.DictReader(f)
def score(series):
    assert len(series) in (12000,36000)
    prev=1.;asleep='';track=[];squares=[set() for _ in series[::12000]]
    totals=Counter();events=Counter();food=Counter();prior=False
    for t,r in enumerate(series):
        assert int(r['t'])==t and r['sleep']==asleep and float(r['energy'])==prev and not int(r['held'])
        a=not asleep and r['use'] in ('eat','pick')
        b=not asleep and r['bend'] in ('eat','pick')
        choose=int(r['action'])==4
        totals['use']+=a;totals['bend']+=b;totals['both']+=a and b
        totals['runs']+=(a or b) and not prior;prior=a or b
        totals['chosen']+=choose and b;totals['awake']+=not asleep
        totals['useAwake']+=not asleep and choose
        events.update(r['events'].split())
        now=float(r['afterE']);rise=max(0,now-prev)
        if r['food']:
            food[r['food']]+=1;totals['meals']+=rise
            assert choose and float(r['gain'])==rise
        elif asleep=='faint':totals['lying']+=rise
        totals['gained']+=rise
        prev=now;asleep=r['afterSleep']
        totals['weak']+=asleep=='faint';totals['low']+=now<=.30;totals['energy']+=now
        x,y=(round(float(r[k])*100)/100 for k in ('X','Y'))
        totals['inside']+=-7<=x<=24 and -11<=y<=11
        squares[t//12000].add((int(x//1),int(y//1)))
        track.append(None if asleep else (x,y))
    n=len(series);c=totals;meals=events['eat'];usable=c['use']+c['bend']-c['both']
    assert sum(food.values())==meals==food['food']+food['fruit']+food['mushroom']
    return dict(lived_ticks=n,weak_ticks=c['weak'],meals_eaten=meals,bread=food['food'],fruit=food['fruit'],
        mushroom=food['mushroom'],energy_from_eating=c['meals'],faints=events['faint'],
        lying_recovery_frac=s53.ratio(c['lying'],c['gained']),energy_from_lying=c['lying'],energy_gained=c['gained'],
        mean_energy=c['energy']/n,low_energy_frac=c['low']/n,squares_a_day=mean(map(len,squares)),
        longest_stay_awake_days=s53.longest(track)/12000,beyond_fence_frac=1-c['inside']/n,in_fence_frac=c['inside']/n,
        usable_opportunities=usable,eat_per_opportunity=s53.ratio(meals,usable),use_ticks=c['use'],
        bend_use_ticks=c['bend'],both_ticks=c['both'],exposure_runs=c['runs'],executable_opportunities=c['bend'],
        eat_per_executable=s53.ratio(meals,c['bend']),bend_at_opportunity=c['chosen'],awake=c['awake'],bend_awake=c['useAwake'])

def main():
    off=defaultdict(list)
    for r in rows('off.csv'):off[r['arm'],int(r['seed'])].append(tuple(int(r[k]) for k in ('G','F','C','L','ns')))
    checks=[];detail=[];traces=[]
    for a in s53.ARMS:
        for signal in ('ON','OFF'):
            rnd=a=='random'
            if not rnd:
                data=json.load(open(a+signal+'.json'))
                assert data['ok'] and sum(x['ok'] for k,x in data.items() if k!='ok')==9
                checks.append(dict(arm=a,signal=signal,**{k:x['what'] for k,x in data.items() if k!='ok'}))
            for seed in (3,4,5):
                path=Path('raw')/f'{"random" if rnd or signal=="OFF" else a}-{seed}.csv'
                s=list(rows(path));assert len(s)==36000
                if not rnd and signal=='OFF':
                    stats=off[a,seed];assert len(stats)==36000
                    for r,z in zip(s,stats):r.update(zip(('G','F','C','L','ns'),z))
                if signal=='ON':
                    traces.append(dict(arm=a,seed=seed,sha256_except_ns=hashlib.sha256(b''.join(line.rsplit(b',',1)[0]+b'\n' for line in path.read_bytes().splitlines())).hexdigest()))
                for n in (12000,36000):
                    part=s[:n]
                    med,p99=np.percentile([int(r['ns']) for r in part],[50,99])/1e6
                    detail.append(dict(arm=a,signal=signal,seed=seed,ticks=n,wrapper_version='cd40bca',senses='body hearing rays' if not rnd else 'unused',
                      macros=4,ticks_per_decision=1,adapter_proxy=0,check='9/9' if not rnd else '',
                      core_bytes=2949 if not rnd else 4,birth_bytes=2993 if not rnd else 4,
                      first_bytes=3130 if not rnd else 4,end_bytes=3130 if not rnd else 4,growth_per_obs=0,
                      ms_median=med,ms_p99=p99,timing='rng' if rnd else 'act' if signal=='ON' else 'graph_only',
                      shared_path=path.stem,maxG=max(int(r['G']) for r in part),meanG=mean(int(r['G']) for r in part),
                      **score(part)))
    write('gate.csv',checks);write('hashes.csv',traces);write('score.csv',detail)
    summary=[]
    for signal in ('ON','OFF'):
        for r in s53.pooled([v for v in detail if v['signal']==signal]):
            summary.append(dict(signal=signal,**r))
    write('summary.csv',summary)
if __name__=='__main__':main()
