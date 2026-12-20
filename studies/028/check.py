from run import *
from statistics import median
def read(p):return list(csv.DictReader(open(HERE/p)))
allrows=read('results.csv')
rows=[d for d in allrows if d['horizon']=='128' and d['k']=='8']
def report(ds):
    print(len(ds),sum(int(d['f'])>0 for d in ds),sum(d['g']==d['tc'] for d in ds),sum(int(d['conflicts'])>0 for d in ds),Counter(d.get('wperiod') for d in ds),median(int(d['g'])/int(d['tc']) for d in ds))
for rule,p in [('3','1'),('3','0'),('5','0')]:
 for c in ['sync','shared','jitter','exp','local']:
    ds=[d for d in rows if (d['rule'],d['protect'],d['clock'])==(rule,p,c)]
    print(rule,p,c,end=' ');report(ds)
tc={d['song']:d['tc'] for d in rows}
for name in ['off','split','whole']:
    ds=[dict(d,tc=tc[d['song']]) for d in read('controls.csv') if d['clock']==name]
    print(name,end=' ');report(ds)
assert len(allrows)==2358
assert all(int(d['g'])<=int(d['tc']) and int(d['f'])<=int(d['g']) for d in allrows)
assert not any(int(d['conflicts']) for d in allrows if d['clock'] in ['jitter','exp'])
old={(d['song'],d['rule'],str(int(d['feedback']=='protect'))):d for d in read('../025/results.csv') if d['rate']=='4' and d['mode']=='active' and d['k']=='8' and d['feedback'] in ['base','protect']}
for d in rows:
 if d['clock']=='sync' and int(d['wperiod'])>=0:
    o=old[d['song'],d['rule'],d['protect']]
    assert max(1,int(d['wperiod']))==int(o['wperiod'])
    assert int(o['gmin'])<=int(d['g'])<=int(o['gmax'])
