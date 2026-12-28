"""Cross-table consistency and a byte-level OFF vs pure regression."""
from pathlib import Path
import csv,pickle
from itertools import groupby
from examples.track1_wrapper import Track1Mind
from mind54 import Engine,advance
from live import sense,World
from score import rows,write

def check():
    a=list(rows('audit.csv'))
    s=list(rows('score.csv'))
    p=list(rows('causal_probe.csv'))
    assert len(a)==48 and len(s)==60
    assert len(list(rows('gate.csv')))==8
    assert len(list(rows('pulse.csv')))==792
    for u in a:
        if u['signal']=='OFF':
            assert all(int(u[key])==0 for key in ('sigPlus','sigMinus','changed','nonTie'))
        assert int(u['changed'])<=int(u['nonTie'])
        if u['arm']=='pin':assert int(u['up'])==0
        if u['arm'] in ('pin','cueConfirm'):assert int(u['down'])==0
    for r in s:
        assert r['lived_ticks']==r['ticks']
        assert r['growth_per_obs']=='0'
        if r['signal']=='OFF':
            v=next(x for x in s if x['arm']=='random' and x['signal']=='ON' and x['ticks']==r['ticks'] and x['seed']==r['seed'])
            for k in ('mean_energy','meals_eaten','faints','in_fence_frac','usable_opportunities'):assert r[k]==v[k]
    for r in p:
        assert int(r['usable_removed'])==int(r['eat_removed'])==0
        if r['intervention']=='original':
            run='raw/'+r['arm']+'-'+r['seed']+'.csv'
            from itertools import islice
            x=next(islice(rows(run),int(r['t']),None))
            assert int(r['eat_present'])==int(bool(x['food']))
            assert int(r['use_present'])==int(x['action']=='4')
    out=[]
    for seed in (3,4,5):
        snapshot=pickle.load(open(f'raw/random-{seed}-0.pkl','rb'))[0]
        w=World.from_snapshot(snapshot);b=w.beings['guest']
        try:
            agents=[(a,Track1Mind(Engine(a),signal_enabled=False),Engine(a)) for a in ('pin','cueConfirm','missConfirm','absentConfirm')]
            for t in range(128):
                obs=sense(w,b)
                actions=[]
                for arm,m,pure in agents:
                    if t==0:assert len(m.state())==2993
                    act=m.act(obs)
                    assert act==pure.act(obs)
                    assert m.engine.state()==pure.state() and len(m.state())==3130 and len(pure.state())==2949
                    actions.append(act)
                assert all(x==actions[0] for x in actions)
                w.step({'guest':actions[0]})
            for arm,m,pure in agents:
                out.append(dict(arm=arm,seed=seed,observations=128,pure_match=1,state_bytes=2949,wrapped=3130))
        finally:w.close()
    write('pure.csv',out)
if __name__=='__main__':check()

def check_food():
    cases=list(rows('opportunities.csv'))
    for r in rows('score.csv'):
        if r['signal']!='ON' or int(r['ticks'])!=36000:continue
        group=[x for x in cases if x['arm']==r['arm'] and x['seed']==r['seed']]
        assert len(group)==int(r['usable_opportunities'])
        assert sum(int(x['eat_present']) for x in group)==int(r['meals_eaten'])
        assert all(int(x['forced_eat_present'])==1 and int(x['forced_eat_removed'])==0 for x in group)
if __name__=='__main__':check_food()
