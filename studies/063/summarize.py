import pandas as pd
import hashlib
from pathlib import Path
def join(tag,cols):
    z=pd.concat([pd.read_csv(f'tmp/{m}.{tag}',names=cols.split()) for m in [6,7]],ignore_index=True)
    z.to_csv(tag+'.csv',index=False)
    return z
p=join('phase','mode t use early nextInput blocked actualW late nextRead unrestrictedRead pivots viaHub')
g=join('groups','mode afterResponse level tie n unique pairs readConflict pivotConflict opposite preChanges repeatedReadGroups')
r=join('guard','mode inert changed neutral read rollback')
refs=pd.read_csv('../060/hashes.csv').set_index('tape')
for m,seed in [(6,4),(7,3)]:
    name=f'M{m}absentConfirmON-{seed}'
    f=Path(f'../061/raw/{name}.csv')
    assert hashlib.sha256(b''.join(l.rsplit(b',',1)[0]+b'\n' for l in f.read_bytes().splitlines())).hexdigest()==refs.loc[name,'sha256_except_ns']
a=pd.read_csv('../062/reads.csv')
for k,j in [('mode','mode'),('t','t'),('early','missAtWrite'),('blocked','F45afterAction'),('late','missNext'),('nextRead','nextRead')]:
    assert (p[k]==a[j]).all()
assert (p.use==a.pivotal+1).all()
assert (r[['inert','changed','neutral','read','rollback']].values==pd.read_csv('../062/guard.csv')[['inert','changed','noTarget','read','rollback']].values).all()
p.groupby(['mode','early','late','blocked','nextInput']).size().reset_index(name='n').to_csv('timing.csv',index=False)
print(p.groupby('mode').sum().to_string())
