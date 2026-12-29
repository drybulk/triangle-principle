import pandas as pd
from pathlib import Path
def read(ext,names):
    return pd.concat([pd.read_csv(p,names=names,dtype={'history':str}) for p in sorted(Path('tmp').glob('*Confirm?.'+ext)) if p.stat().st_size],ignore_index=True)
def save(d,n):d.to_csv(n+'.csv',index=False,lineterminator='\n')
keys='mode law k phase link obs wait drift'.split()
a=read('data',keys+'half view n exact reverse policy opposite unique changed runs follow ends hit false'.split())
b=read('meta',keys+'half born reuse busy ambiguous up down peak released overlap held full'.split())
assert len(a)==28800 and len(b)==4752
save(read('cases',keys+'seed t view mask single cut history'.split()),'cases')
save(b,'pool')
v='n exact reverse policy opposite unique changed runs follow ends hit false'.split()
for parity in (0,1):
 d=a[(a.drift==-1)==bool(parity)]
 assert d.groupby(['k','view']).n.sum().eq(110592 if parity else 1105920).all()
 part='parity' if parity else 'and'
 if parity:save(d,'parity')
 else:save(d.query("view in ['inner','vote','confirmed'] and k>0"),'and')
 summary=d.groupby(['k','view'])[v].sum().reset_index()
 print(part,summary.to_string(index=False))
 save(summary,part+'_sum')
base=a.query('k==0 and view=="vote"')
assert base.policy.sum()==0
hist=pd.read_csv('../065/parity.csv')
for view,old in [('vote','vote'),('hub','hub10'),('source','source10')]:
 z=a.query('drift==-1 and k==0 and view==@view').merge(hist.query('view==@old'),on='mode law phase link wait half'.split(),validate='1:1')
 assert len(z)==144 and (z.exact==z.hit_y).all() and (z.opposite==z.reverse_y).all()
m=pd.read_csv('music.csv')
ref=pd.read_csv('../064/music.csv').query('mode==7 and k==0')
z=m.query('k==0').merge(ref,on=['song','lap'],validate='1:1')
assert len(z)==180 and (abs(z.one_x-z.one_y)<1e-8).all() and (z.n==z.candidates).all() and (z.h==z.hits).all()
m['wins']=m.equal>m.ref+1e-8;m['loss']=m.equal<m.ref-1e-8
save(m.drop(columns=['song','peak']).groupby(['lap','k']).sum().reset_index(),'chorale')
assert len(pd.read_csv('gate.csv'))==8
r=pd.read_csv('rect.csv')
assert len(r)==1152
z=r.query('view==3').merge(a.query('view=="inner" and drift==-1 and k!=0'),on="mode law k phase link wait half".split(),validate="1:1")
assert len(z)==288 and (z.exact_x==z.exact_y).all() and (z.reverse_x==z.reverse_y).all()
assert pd.read_csv('guard.csv').allocations.sum()==0
assert pd.read_csv('wrapper.csv').same.sum()==8
print(r.groupby(['k','view']).sum(numeric_only=True).iloc[:,-9:].to_string())
