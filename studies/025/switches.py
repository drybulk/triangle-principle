"""Switch off feedback or stop expiration at every confirmed long-cycle phase."""
from core import switch,wp
from reference25 import score_cycle, HERE
from concurrent.futures import ProcessPoolExecutor
import csv

def check(x):
    rate,r,k,s=[int(x[key]) for key in ('rate','rule','k','song')]
    mode,fb=x['mode'],x['feedback']
    cycle=score_cycle((rate,r,k,mode,fb,s))[2]
    assert wp(cycle)==int(x['wperiod'])
    results=[]
    for condition,b,hold in [('eternal',fb,True),('off','base',False)]:
        counts=switch(cycle,k,r,mode,b,hold)
        results.append('/'.join(f'{p}:{n}' for p,n in sorted(counts.items())))
    return [rate,r,k,mode,fb,s,wp(cycle),*results]

if __name__=='__main__':
    with (HERE/'results.csv').open() as f:
        cases=[x for x in csv.DictReader(f) if x['feedback'] in ('ignite','suppress') and int(x['wperiod'] or 0)>2]
    with (HERE/'switches.csv').open('w',newline='') as out, ProcessPoolExecutor(5) as pool:
        w=csv.writer(out,lineterminator='\n')
        w.writerow('rate rule k mode feedback song wperiod eternal off'.split())
        for row in pool.map(check,cases):
            w.writerow(row)
            out.flush()
