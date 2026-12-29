import csv,sys
from collections import defaultdict
from pathlib import Path
def read(p):
    with open(p) as f:return list(csv.DictReader(f))
def scene(r):return tuple(int(r[k]) for k in ('seed','t','group'))
single=defaultdict(dict)
for r in read('../060/causal_probe.csv'):
    k=scene(r);i=int(r['remove']);x=int(r['mask'])&~96
    assert single[k].setdefault(i,x)==x
assert len(single)==27
with open('tmp/single','w') as f:
    for k,s in sorted(single.items()):print(*k,s[0],s[1],0,file=f)
if __name__=='__main__' and len(sys.argv)>1:
    a=sum([read(f'tmp/approach{i}.csv') for i in [3,4,5]],[])
    assert len(a)==153*4
    with open('approach.csv','w') as f:
        w=csv.DictWriter(f,list(a[0]),lineterminator='\n');w.writeheader();w.writerows(a)
    multi=defaultdict(dict)
    for r in a:
        k=scene(r);x=int(r['present'])&~96;y=int(r['removed'])&~96
        u=(x,y,int(r['move']))
        assert multi[k].setdefault(int(r['j']),u)==u
    assert single.keys()==multi.keys()
    with open('tmp/multi','w') as f:
        for k,s in sorted(multi.items()):
            print(*k,*(v for j in range(-3,1) for v in s[j]),file=f)
