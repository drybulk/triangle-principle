import pandas as pd
def read(name):return pd.read_csv(name+'.csv')
def compare(a,b,keys,cols):
    x=a.sort_values(keys).reset_index(drop=True)
    y=b.sort_values(keys).reset_index(drop=True)
    for col in keys+cols:
        assert list(x[col])==list(y[col]),col
m=read('mixed')
assert len(m)==18000 and not m.isna().any().any()
prior=read('../069/runs').query("law=='sufficient' and bi==1 and k==3 and arm<3")
compare(m.query('gate==0 and local==0 and scene==0'),prior.drop(columns='cut').rename(columns={'bothExact':'both','cutGood':'cut','keepBoth':'hold'}),['mode','seed','arm'],'exact best both cut pass hold'.split())
s=read('summary')
for scene in [0,1,3,4]:
    t=s.query('gate==7 and local==5 and scene==@scene').sort_values('arm')
    assert t.iloc[1]['pass']==48 and t.iloc[2].hold==4608 and not t.full.sum()
a=read('audit')
for (scene,phase),d in a.groupby(['scene','phase']):
    z=s.query('scene==@scene and arm==@phase and gate==7 and local==5').iloc[0]
    assert z.wEssential==d.required.sum() and z.wFlip==(d.flipGood+d.flipBad).sum()
assert a.changes.sum() and a.directNew.sum()
b=read('bundles')
compare(b.query('gate==0 and local==0'),read('../069/bundles').query('bi==1 and k==3'),['song','lap'],'tp fp fullPool lostTP removedFP'.split())
assert len(b)==8640
g=read('guard')
assert g.rollback.sum()==36864 and g.null.sum()==512 and g.allocs.sum()==0
assert min(g.clock)>0 and min(g.sufficient)>0
f=read('field').query('gate==7 and local==5')
assert len(f)==4 and f.full.sum()==0 and min(f.up)>0
for k in range(3):
    q=read('music').query('k==@k')
    compare(q,read('../069/music').query('k==0'),['song','lap'],'n h one full external'.split())
assert len(read('madang'))==4 and read('wrapper').same.sum()==4
print('OK')
