import pandas as pd
def read(name):return pd.read_csv(name+'.csv')
def compare(a,b,keys,cols):
    x=a.sort_values(keys).reset_index(drop=True)
    y=b.sort_values(keys).reset_index(drop=True)
    for col in keys+cols:
        assert list(x[col])==list(y[col]),col
m=read('mixed')
assert len(m)==12096 and not m.isna().any().any()
prior=read('../069/runs').query("law=='sufficient' and bi==1 and k==3 and arm<3")
compare(m.query('gate==0 and local==0 and scene==0'),prior.drop(columns='cut').rename(columns={'bothExact':'both','cutGood':'cut','keepBoth':'hold'}),['mode','seed','arm'],'exact best both cut pass hold'.split())
s=read('summary')
for (gate,phase),a in read('path').groupby(['gate','phase']):
    t=s.query('gate==@gate and local==1 and scene==1 and arm==@phase').iloc[0]
    assert t.correctFlip==a.good.sum() and t.wFlip==(a.good+a.bad).sum()
b=read('bundles')
compare(b.query('gate==0 and local==0'),read('../069/bundles').query('bi==1 and k==3'),['song','lap'],'tp fp fullPool lostTP removedFP'.split())
assert len(b)==5040 and len(read('field'))==112
g=read('guard')
assert g.rollback.sum()==36864 and g.null.sum()==512 and g.nullReplacement.sum()==512 and not g.allocs.sum()
assert g[['active','surprise','priority','sufficient']].min().min()>0
assert b.query('gate==5 and local==1').evict.sum()>0
for k in [0,1,2,7,8]:
    compare(read('music').query('k==@k'),read('../069/music').query('k==0'),['song','lap'],'n h one full external'.split())
assert len(read('madang'))==4 and read('wrapper').same.sum()==4
print('OK')
