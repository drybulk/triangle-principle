from pathlib import Path
import pandas as pd
import hashlib
def read(name):return pd.read_csv(name+'.csv')
def save(x,name):x.to_csv(name+'.csv',index=False,float_format='%.9f')
def wins(x,y):return (x>y+1e-8).astype(int)
a=read('music')
assert len(a)==1080
a['W']=wins(a.equal,a.ref);a['L']=wins(a.ref,a.equal)
z=a.groupby(['mode','k','lap'],as_index=False).sum().drop(columns='song')
save(z,'chorale')
old=read('../060/chorale/paired').query("arm=='missConfirm' and mode in (6,7)")
b=a.query('k==0 and lap==3').merge(old,on=['song','mode'],validate='1:1')
assert len(b)==120
for c in ['one','full','candidates','hits','up','down']:
    assert (abs(b[c+'_x']-b[c+'_y'])<1e-8).all()
refs=read('../060/hashes').set_index('tape')
for m,s in [(6,4),(7,3)]:
    key=f'M{m}absentConfirmON-{s}'
    data=Path('../061/raw/'+key+'.csv').read_bytes().splitlines()
    assert hashlib.sha256(b''.join(l.rsplit(b',',1)[0]+b'\n' for l in data)).hexdigest()==refs.loc[key,'sha256_except_ns']
p=read('phase')
r=read('../063/phase')
for c,q in zip('mode t early blocked input late0'.split(),'mode t early blocked nextInput late'.split()):
    assert (p[c]==r[q]).all()
assert (p.pivotal==r.use-1).all() and (p.lateA==p.lateB).all() and (p.lateA==1-p.blocked).all()
save(p.groupby(['mode','pivotal','early','late0','lateA','blocked','input']).size().reset_index(name='n'),'timing')
tr=read('trace')
assert len(tr)==3*p.pivotal.sum()
tr['altered']=((tr.existingF+tr.newG)>0).astype(int)
tr['merged']=tr.altered-tr.afterAll
assert tr.merged.min()==0
save(tr.groupby(['mode','scope'],as_index=False).sum().drop(columns='t'),'paths')
assert len(read('gate'))==12 and read('invariant').identical.min()==1
print(read('paths').to_string(index=False))
