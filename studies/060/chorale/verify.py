import csv
from itertools import groupby
def read(f):
    with open(f) as src:
        return list(csv.DictReader(src))
def write(f,rows):
    with open(f,'w') as out:
        w=csv.DictWriter(out,rows[0],lineterminator='\n')
        w.writeheader();w.writerows(rows)
rows=read('tmp/rows.csv')
assert len(rows)==60*3*3*7
ref={(r['arm'],r['mode'],r['lap']):r for r in read('../../059/chorale.csv') if r['clock']=='0'}
def key(r):return r['arm'],r['mode'],r['lap']
totals=[]
for (a,k,l),rs in groupby(sorted(rows,key=key),key):
    rs=list(rs)
    assert len(set(r['song'] for r in rs))==60
    t=dict(arm=a,mode=k,lap=l)
    for field in 'candidates hits full G F dropOld silentOld dropFresh up down triangles P births deltaF only6 onlyAlt leftNew rightNew'.split():
        t[field]=sum(int(r[field]) for r in rs)
    for field in 'one equal ref sizePart hitPart eq6 ref6'.split():
        t[field]=round(sum(float(r[field]) for r in rs),8)
    pair=[float(r['equal'])-float(r['ref']) for r in rs]
    t.update(W=sum(v>1e-8 for v in pair),L=sum(v< -1e-8 for v in pair))
    pair6=[float(r['eq6'])-float(r['ref6']) for r in rs]
    t.update(W6=sum(v>1e-8 for v in pair6),L6=sum(v< -1e-8 for v in pair6))
    if k in '0256':
        b=ref[a,k,l]
        for x,y in [('one','one'),('equal','eq'),('ref','ref'),('full','full'),('up','up'),('down','down'),('W','W'),('L','L')]:
            assert abs(t[x]-float(b[y]))<1e-6
    totals.append(t)
write('summary.csv',totals)
write('paired.csv',[r for r in rows if r['lap']=='3' and r['arm']=='missConfirm'])
