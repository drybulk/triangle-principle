import csv,hashlib
from pathlib import Path
from collections import Counter,defaultdict
def rows(p):
    with open(p) as f:return list(csv.DictReader(f))
def save(p,r):
    with open(p,'w') as f:
        w=csv.DictWriter(f,list(r[0]),lineterminator='\n')
        w.writeheader();w.writerows(r)
a=rows('causal_probe.csv')
K=lambda r:(r['arm'],r['seed'],r['t'])
ep={K(r):r for r in rows('exposures.csv')}
p={K(r):r for r in a if r['remove']=='0'}
q={K(r):r for r in a if r['remove']=='1'}
assert len(a)==2*len(ep) and p.keys()==q.keys()==ep.keys()
stats=defaultdict(Counter)
for k,r in p.items():
    s=q[k];e=ep[k]
    assert all(r[j]==e[j] for j in ('action','tie','ties','pos','neg'))
    assert r['eat']==e['food'] and r['credit'+r['action']]==e['nextUp'] and float(r['sig'+r['action']])==float(e['nextSig'])
    assert not int(s['eat']) and all(int(s[f'eat{i}'])==0 for i in range(5))
    t=stats[k[0]]
    t['n']+=1;t['prior']+=int(e['prior'])
    for name,keys in [('object',['objects']),('mask',['mask']),('vote',['pos','neg']),('decision',['action'])]:
        t[name]+=any(r[j]!=s[j] for j in keys)
    for z in (r,s):
        tag='removed' if z==s else 'present'
        t[tag+'Use']+=z['action']=='4';t[tag+'Eat']+=int(z['eat'])
        t[tag+'Forced']+=int(z['eat4'])
        t[tag+'Credit4']+=bool(int(z['credit4'])&8)
        t[tag+'OtherCredit']+=sum(bool(int(z[f'credit{j}'])) for j in range(4))
        t[tag+'Positive4']+=float(z['sig4'])>0
        t[tag+'OtherPositive']+=sum(float(z[f'sig{j}'])>0 for j in range(4))
        t[tag+'OtherEat']+=sum(int(z[f'eat{j}']) for j in range(4))
    t['pre4vote']+=bool(int(r['pos'])&8)
    t['vote4pivotal']+=r['without45']!=r['action']
    t['tie_override']+=r['action']!=r['tie']
save('interventions.csv',[dict(arm=k,**v) for k,v in sorted(stats.items())])
check=rows('guard.csv')
assert len(check)==42 and sum(int(r['rollback']) for r in check)==12*72000
assert len(rows('gate.csv'))==16
for r in check:
    if not r['tape'].startswith('M0'):assert int(r['changed'])>0 and int(r['inert'])>0
assert len(rows('routes.csv'))==len(rows('signals.csv'))
assert len(rows('summary.csv'))==28
for s in rows('score.csv'):
    if not int(s['usable_opportunities']):assert s['eat_per_opportunity']==''
print('verified',len(ep),'paired opportunities')
# Do not score the absence of a later opportunity as a choice failure.
post=[]
for r in rows('signals.csv'):
    if int(r['credit'])&8:
        times=[int(t) for arm,seed,t in ep if arm==r['arm'] and seed==r['seed'] and int(t)>=int(r['t'])]
        d=next(j for j in rows('dynamics.csv') if (j['arm'],j['seed'])==(r['arm'],r['seed']))
        post.append(dict(arm=r['arm'],seed=r['seed'],signalTick=r['t'],laterOpportunities=len(times),**{k:d[k] for k in ('C45ticks','available','pivotal','C45drop')}))
save('after.csv',post)
assert len(post)==4 and not sum(z['laterOpportunities'] for z in post)
