from pathlib import Path
import csv
from collections import Counter
here=Path(__file__).resolve().parent
def load(path):
    with path.open() as src:
        for row in csv.DictReader(src):
            yield {key:(int(v) if v and v.lstrip('-').isdigit() else v) for key,v in row.items()}
def key(x):
    return tuple(x[c] for c in ('rate','rule','mode','k','song'))
old={(key(x),x['feedback']):x for x in load(here.parent/'025'/'results.csv')}
runs=list(load(here/'results.csv'))
longs=[x for x in runs if x['wperiod']>2]
fixed=[x for x in longs if x['gperiod']==1 and x['feedback']!='protect']
if __name__=='__main__':
    assert len({(key(x),x['feedback']) for x in runs})==len(runs)==12960
    assert all(x['period'] for x in runs)
    assert all(x['cycle_fresh']==x['cycle_changes']==0 and x['last_change'] and x['freeze_same']==x['off_same']==x['period'] for x in fixed)
    assert all(x['wperiod']==x['realized_period']==x['reused_period'] for x in longs)
    with (here/'summary.csv').open('w',newline='') as out:
        w=csv.writer(out,lineterminator='\n')
        w.writerow('rate rule mode condition n unresolved live full always_partial mean_peak_ratio long fixed_long freeze_keep_all freeze_keep_some'.split())
        for rate in (0,4,8):
            for rule in (0,5,6,3):
                for mode in ('all','active','both'):
                    ids=[key(x) for x in runs if x['feedback']=='ignite' and (not rate or x['rate']==rate) and (not rule or x['rule']==rule) and (mode=='all' or x['mode']==mode)]
                    for condition in ('base','ignite','suppress','novel_ignite','novel_suppress','novel_protect'):
                        if condition.startswith('novel'):
                            b=[x for x in runs if 'novel_'+x['feedback']==condition and (not rate or x['rate']==rate) and (not rule or x['rule']==rule) and (mode=='all' or x['mode']==mode)]
                        else:b=[old[i,condition] for i in ids]
                        h=[x for x in b if x['period']]
                        live=[x for x in h if x['fmax']]
                        p=[x for x in h if x['wperiod']>2]
                        freeze=[sum(x['freeze_min']>=3 for x in p),sum(x['freeze_max']>=3 for x in p)] if condition.startswith('novel') else ['','']
                        w.writerow([rate,rule,mode,condition,len(b),len(b)-len(h),len(live),sum(x['gmin']==x['tc'] for x in live),sum(x['gmax']<x['tc'] for x in live),round(sum(x['gmax']/x['tc'] for x in live)/max(1,len(live)),5),len(p),sum(x['gperiod']==1 for x in p),*freeze])
    for x in fixed:
        print(key(x),x['feedback'],x['wperiod'],x['gmax'],[(old[key(x),f]['wperiod'],old[key(x),f]['gmax']) for f in ['base',x['feedback']]])
