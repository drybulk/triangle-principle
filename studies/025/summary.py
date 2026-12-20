import csv
from pathlib import Path
from collections import defaultdict
here=Path(__file__).resolve().parent
def load(path):
    with path.open() as src:
        for row in csv.DictReader(src):
            yield {key:(int(v) if v and v.lstrip('-').isdigit() else v) for key,v in row.items()}

prior={(x['rate'],x['rule'],x['ttl'] if 'ttl' in x else x['k'],x['mode'],x['song']):x for x in load(here.parent/'024'/'pilot.csv')}
rows=list(load(here/'results.csv'))
assert len(rows)==21600
groups=defaultdict(list)
for x in rows:
    key=x['rate'],x['rule'],x['k'],x['mode'],x['song']
    if x['feedback']=='base':
        old=prior[key]
        for col in 'tc onset period gmin gmax fmin fmax gperiod fperiod'.split():
            assert old[col]==x[col]
        assert old['witness_period']==x['wperiod']
    groups[x['rate'],x['feedback'],x['rule'],x['mode']].append(x)
    groups[x['rate'],x['feedback'],0,'all'].append(x)
with (here/'summary.csv').open('w',newline='') as dst:
    w=csv.writer(dst,lineterminator='\n')
    w.writerow('rate feedback rule mode n unresolved live gate realized reused fixed_G full gate_songs no_obs_loss'.split())
    for key,b in sorted(groups.items()):
        h=[x for x in b if x['period']]
        p=[x for x in h if x['wperiod']>=3]
        w.writerow([*key,len(b),len(b)-len(h),sum(x['fmax']>0 for x in h),len(p),
                    sum(x['realized_period']>=3 for x in h),sum(x['reused_period']>=3 for x in h),
                    sum(x['gperiod']==1 for x in p),sum(x['gmin']==x['tc'] for x in h),
                    len({x['song'] for x in p}),sum(not x['missed_obs'] for x in p)])
