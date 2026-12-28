"""External evaluation only. Link credit to the last executed action."""
import csv,hashlib
from collections import Counter
from pathlib import Path

def rows(file):
    with open(file) as f:return list(csv.DictReader(f))
def save(file, data):
    with open(file,'w') as f:
        w=csv.DictWriter(f,fieldnames=list(data[0]),lineterminator='\n')
        w.writeheader();w.writerows(data)
raw=Path('../054/tier/raw')
support=rows('support.csv')
traces=rows('replay.csv')
assert len(traces)==108 and len(support)==84*9
for logged in rows('../054/tier/hashes.csv'):
    arm,seed=logged['arm'],logged['seed']
    path=raw/f'{arm}-{seed}.csv'
    digest=hashlib.sha256(b''.join(line.rsplit(b',',1)[0]+b'\n' for line in path.read_bytes().splitlines())).hexdigest()
    assert digest==logged['sha256_except_ns']
    if arm=='random':continue
    prev=None
    with path.open() as f:
        for item in csv.DictReader(f):
            if int(item['mask'])&96:
                assert prev and int(prev['t'])+1==int(item['t'])
                for r in support:
                    if (arm,seed,item['t'])==(r['arm'],r['seed'],r['t']):
                        r.update(previous=prev['action'],eat=int(bool(prev['food'])),same=int(prev['action']==r['action']))
            prev=item
credits=[]
for e in rows('events.csv'):
    if e['upMask']=='0':continue
    match,=[r for r in support if all(r[k]==e[k] for k in ('arm','seed','encoding','multi','t','action'))]
    assert e['phase']=='0' and match['path']=='1'
    credits.append(match)
save('credit.csv',credits)
out=[]
for enc in '012':
    for m in '012':
        def select(group):
            return [r for r in group if (r['encoding'],r['multi'])==(enc,m)]
        scores=select(traces)
        assert len(scores)==12
        z=dict(encoding=enc,multi=m)
        for k in list(scores[0])[4:-1]:
            z[k]=sum(int(r[k]) for r in scores)
        z['maxG']=max(int(r['maxG']) for r in scores)
        paths=select(support)
        assert len(paths)==84
        for q,stem in [(paths,'all'),([r for r in paths if r['same'] and r['sign']=='5'],'lastPlus')]:
            for kind in ('missing','00','01','10','11'):
                z[stem+kind]=sum(('missing' if '0' in (r['first'],r['second']) else r['firstF']+r['secondF'])==kind for r in q)
        z['matched']=sum(r['same'] for r in select(credits))
        assert z['actionC']==len(select(credits))
        out.append(z)
save('summary.csv',out)
