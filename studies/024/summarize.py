import csv
from pathlib import Path
here=Path(__file__).resolve().parent
with (here/'pilot.csv').open() as f:
    a=[{k:int(v) if k!='mode' else v for k,v in x.items()} for x in csv.DictReader(f)]
assert len(a)==len({(x['rate'],x['rule'],x['mode'],x['k'],x['song']) for x in a})==8640
with (here/'summary.csv').open('w',newline='') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow('rate rule mode k n live full ever_full partial90 F_long birth_long witness_long reread_long switch_long passive quiet_support origin_loss extinct obs missed'.split())
    for rate in (4,8):
        for r in (5,6,3):
            for mode in ('active','read','both','reinsert'):
                for k in (0,2,3,4,5,6,8):
                    b=[x for x in a if (x['rate'],x['rule'],x['mode'])==(rate,r,mode)
                       and (not k or x['k']==k*rate//4)]
                    assert len(b)==(60 if k else 360)
                    def num(test):
                        return sum(test(x) for x in b)
                    w.writerow([rate,r,mode,k*rate//4,len(b),num(lambda x:x['fmax']>0),
                        num(lambda x:x['gmin']==x['tc']),num(lambda x:x['gmax']==x['tc']),
                        num(lambda x:0<x['gmax']*10<9*x['tc']),
                        *[num(lambda x:x[key]>2) for key in ('fperiod','birth_period','witness_period','reused_birth_period','switch_fperiod')],
                        *[num(lambda x:x[key]>0) for key in ('static_passive','quiet_origin','cut_lost','cut_all')],
                        *[num(lambda x:x[key]) for key in ('obs','missed_obs')]])
assert all(x['long_read_edges']==0 and x['proposal_period']<=2 for x in a if x['mode']=='read')
