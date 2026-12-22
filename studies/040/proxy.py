"""No identity labels in the cue. Score using original voices only afterward."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS
from collections import Counter
from itertools import product
import csv
out=[]
for s in SONGS:
    count=Counter()
    for l,m,r in zip(s['seq'],s['seq'][1:],s['seq'][2:]):
        for i,j in product(range(4),repeat=2):
            a,b,c=l[i],m[i],r[j]
            if 'rest' in (a,b,c) or m[j]!=b or len({a,b,c})<3:continue
            count[(m.count(b),i==j)]+=1
    for b in range(1,5):
        assert b!=1 or not count[b,False]
        out.append(dict(song=s['id'],multiplicity=b,same=count[b,True],cross=count[b,False]))
with open('proxy.csv','w') as f:
    w=csv.DictWriter(f,fieldnames=list(out[0]),lineterminator='\n');w.writeheader();w.writerows(out)
for b in range(1,5):
    print(b,[sum(r[k] for r in out if r['multiplicity']==b) for k in ('same','cross')])
