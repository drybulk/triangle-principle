"""Reconcile the all-gate control with 026 and aggregate paired comparisons."""
from collections import Counter
from pathlib import Path
import csv
here=Path(__file__).resolve().parent
def load(path):
    with path.open() as src:
        for row in csv.DictReader(src):
            yield {k:int(v) if v.lstrip('-').isdigit() else v for k,v in row.items()}
def key(x):return tuple(x[k] for k in ('rate','rule','k','mode','feedback','song'))
def compare():
    rows=list(load(here/'results.csv'))
    old={key(x):x for x in load(here.parent/'026'/'results.csv')}
    data={(key(x),x['gate']):x for x in rows}
    assert len(data)==len(rows)==38880 and all(x['period'] for x in rows)
    for i,x in old.items():
        assert dict(x,gate='all')==data[i,'all']
    long=[x for x in rows if x['wperiod']>2]
    assert all(x['wperiod']==x['reused_period']==x['realized_period'] and x['freeze_min']>0 for x in long)
    with (here/'summary.csv').open('w',newline='') as out:
        w=csv.writer(out,lineterminator='\n')
        w.writerow('rule feedback gate n live full nonfull_live long fixed_long no_expiry_all_phases no_expiry_any_phase without_lost_obs_fixed'.split())
        for r in (0,3,5,6):
            for fb in ('ignite','suppress','protect'):
                for gate in ('all','single','multi'):
                    b=[x for x in rows if (not r or x['rule']==r) and x['feedback']==fb and x['gate']==gate]
                    live=[x for x in b if x['fmax']]
                    p=[x for x in b if x['wperiod']>=3]
                    w.writerow([r,fb,gate,len(b),len(live),sum(x['gmin']==x['tc'] for x in live),sum(x['gmax']<x['tc'] for x in live),len(p),sum(x['gperiod']==1 for x in p),sum(x['freeze_min']>=3 for x in p),sum(x['freeze_max']>=3 for x in p),sum(x['gperiod']==1 and not x['missed_obs'] for x in p)])
    for mode in ('ignite','suppress'):
        for fixed in (False,True):
            def hit(x):return x['wperiod']>2 and (not fixed or x['gperiod']==1)
            print(mode,fixed,Counter(''.join(str(int(hit(data[i,g]))) for g in ('all','single','multi')) for i in old if i[4]==mode))
def counts():
    rows=list(load(here/'events.csv'))
    assert len(rows)==306
    with (here/'counts.csv').open('w',newline='') as out:
        w=csv.writer(out,lineterminator='\n')
        fields=list(rows[0])[10:]
        w.writerow(['group','stage','multi','runs_with_break','runs_same_G','runs_both_same']+fields)
        for subset in ('all','fixed','varying'):
            for stage in (-1,0,1,2):
                for multi in (0,1):
                    b=[x for x in rows if (subset=='all' or (x['distinct_G']==1)==(subset=='fixed')) and (stage<0 or x['stage']==stage) and x['multi']==multi]
                    w.writerow([subset,stage,multi]+[len({key(x) for x in b if x[k]}) for k in ('broken','same_G','both_same')]+[sum(x[k] for x in b) for k in fields])
if __name__=='__main__':
    compare()
    counts()
