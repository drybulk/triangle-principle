import pandas as pd
import numpy as np
from pathlib import Path
keys='mode law phase link obs wait drift'.split()
def read(s,cols):
    return pd.concat([pd.read_csv(p,names=keys+cols) for p in sorted(Path('tmp').glob('*Confirm.'+s))],ignore_index=True)
def save(f,x):x.to_csv(f+'.csv',index=False,float_format='%.6g',lineterminator='\n')
views=['vote','hub10','source10','sourceXOR','sourceOR','hubOR']
names='half n sDown cmdDown early earlyTrue respDown gapDown up wrong multi two sole held both old full internal nonempty observed hadOld dropSum hadNew firstSum pairSum risk missRisk choice yes bad eligible exclusive bothRescue'.split()
cols=[v+str(i) for v in views for i in range(16)]
raw=read('dist',names+cols)
assert len(raw)==2160
assert not raw.query('half==0').drop(columns='drift').duplicated(keep=False).eq(False).any()
raw=raw[(raw.half==1)|(raw.drift==3)].copy()
save('distribution',raw)
z=raw[keys+names].copy()
for v in views:
    a=raw[[v+str(i) for i in range(16)]].values
    assert (a.sum(1)==768).all()
    z[v+'AND']=a[np.arange(len(a)),1<<z.drift.values]
    z[v+'old']=a[:,8]
    z[v+'policy']=np.where(z.drift==3,a[:,9],a[:,6])
    z[v+'diff']=a[:,[i for i in range(16) if i%4!=i//4]].sum(1)
    z[v+'margin']=(a@np.array([[4*((i>>t)&1)-i.bit_count() for t in range(4)] for i in range(16)]))[np.arange(len(a)),z.drift]/(3*768)
save('counts',z)
h=read('row','seed oldStart fell acquired pair final'.split()+[v+s for v in views for s in ['when','best','stable']])
assert len(h)==25920
rates=h.groupby(keys,as_index=False)[['oldStart','fell','acquired','pair']].sum()
r=z.query('half==1').merge(rates,on=keys)
assert (r.hadOld==r.oldStart).all()
for name,col,div in [('drop','dropSum','fell'),('new','firstSum','acquired'),('bothNew','pairSum','pair')]:r[name+'Mean']=r[col]/r[div].replace(0,np.nan)
save('recovery',r[keys+'hadOld fell dropMean hadNew acquired newMean pair bothNewMean'.split()])
save('witness',read('example','view mask seed t history'.split()))
timing=[]
for key,group in h.groupby(keys):
    for v in views:
        a,b,c=map(lambda col:group[v+col],['when','best','stable'])
        timing.append([*key,v,(a>0).sum(),a[a>0].mean(),b.max(),(c>0).sum(),c[c>0].mean()])
save('windows',pd.DataFrame(timing,columns=keys+'view once mean longest four firstFourMean'.split()))
# Compare response-time structures and post-action AND windows with no-drift
# histories on the same schedules. Both exact and spurious C bits are audited.
def pair(t):return (1<<(t%2))|(4<<(t//2))
match=keys[:-1]+['seed']
pre=h.query('drift==3')[match+['final']].rename(columns=dict(final='stationary'))
res=h.query('drift!=3').merge(pre,on=match,validate='many_to_one')
for kind in ['stationary','final']:
    res[kind+'New']=[int((x&pair(t))==pair(t) and not (x&(pair(3)&~pair(t)))) for x,t in zip(res[kind],res.drift)]
    res[kind+'Exact']=[int(x==pair(t)) for x,t in zip(res[kind],res.drift)]
res['gain']=((res.finalExact==1)&(res.stationaryExact==0)).astype(int)
res['loss']=((res.finalExact==0)&(res.stationaryExact==1)).astype(int)
save('paired',res.groupby(keys,as_index=False)['stationaryNew finalNew stationaryExact finalExact gain loss'.split()].sum())
assert not z.voteAND.sum() and not z.votepolicy.sum()
assert not z.query('phase>0').hub10diff.sum()
assert not z.query("obs=='Z'").votediff.sum()
assert z.n.sum()==1105920
