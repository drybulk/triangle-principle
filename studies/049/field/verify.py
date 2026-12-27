import csv
from pathlib import Path

def read(p):
    with Path(p).open() as f:
        return list(csv.DictReader(f))

old=read('../../048/field_graph.csv')
cs=read('credit.csv')
ss=read('score.csv')
checks=0
for row in ss:
    arm,kind,w,r=[row[k] for k in ('arm','kind','wait','readout')]
    if kind in ('all','simul') and arm not in ('hit','sole') and r in ('G','W','P'):
        rows=[o for o in old if o['arm']==arm and int(o['t'])==9+int(w) and (kind=='all' or (o['other']=='42' and int(o['hs'])))]
        assert len(rows)==int(row["n"]),(row,len(rows))
        for dest,src in [('velocity','velocity'),('heard','sound')]:
            assert int(row[dest])==sum(int(o[src+r]) for o in rows),row
            checks+=1
    if r=='L' and arm in ('hit','sole') and kind!='shuffle':
        c,=[c for c in cs if all(c[k]==row[k] for k in ('arm','kind','interval','laps'))]
        for dest,role in [('velocity','v'),('opposite','opposite'),('nCandidates','')]:
            total=sum(int(c[a+b]) for a in ([role] if role else ('v','opposite','other','audio')) for b in ('First','Second','Both'))
            assert total==int(row[dest]),(c,row)
            checks+=1
print(checks,'checks passed')
