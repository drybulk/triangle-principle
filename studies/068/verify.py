import pandas as pd, sys
d=pd.read_csv('parity.csv')
r=d.query('flip==1')
a=r.query('k==0').reset_index(drop=True)
b=pd.read_csv('../067/gate.csv')
for k in 'mode law bi seed half exact reverse up down readC fire learn'.split():
    assert a[k].equals(b[k])
assert a.best.equals(b.maxRun)
assert len(d)==3072 and len(open('core.hpp').readlines())==73
g=pd.read_csv('guard.csv')
assert g.rollback.sum()==36864 and g.null.sum()==512 and not g.allocs.sum()
assert g[['active','coOnly','localOnly']].min().min()>0
p=d.groupby(['k','law','bi','flip','half'])
table=p['exact reverse up down readC cut old retired released mixed blocked fullC pass'.split()].sum()
table['bestMin']=p.best.min()
table['bestMax']=p.best.max()
table['peak']=p.peak.max()
table.to_csv('summary.csv')
x=d.query("k==3 and bi==0 and law=='absentConfirm'")
z=x.query('flip==1')
assert z['pass'].sum()==48 and z.best.min()>=4
assert (z.query('half==1').released==1).all()
assert z.query('half==0').cut.min()>0
assert x.query('flip==0').released.sum()==0
assert not x.mixed.sum() and not x.blocked.sum()
print('Read in both halves',z.query('half==1 and cut>0').shape[0])
t=pd.read_csv('trace.csv')
t['noC']=t.withoutC==t.target
t['noD']=t.withoutD==t.target
t['correct']=t.table==t.target
t['wrongRead']=(t.readCut>0)&((t.target&(2**t.pair))==0)
t['correctCut']=(t.readCut>0)&t.correct
t['half']=t.t//32
print(t.groupby(['flip','half'])[['noC','noD','correct','wrongRead','correctCut','readCut']].sum())
rows=[]
for (flip,seed),v in t.query('half==1').groupby(['flip','seed']):
    def first(sel):
        a=v[sel]
        return int(a.t.min()-31) if len(a) else 0
    rows.append([flip,seed,first(v.pending+v.free>0),first(v.free>0),first(v.correct),int(v.readCut.sum()),int(v.correctCut.sum())])
w=pd.DataFrame(rows,columns='flip seed down release exact cut correctCut'.split())
w.to_csv('recovery.csv',index=False)
print(w.query('flip==1').describe())
if 'full' in sys.argv:
    m=pd.read_csv('music.csv')
    ref=pd.read_csv('../066/music.csv').query('k==0')
    for k in range(3):
        v=m.query('k==@k')
        for col in 'song lap n h one full external'.split():
            assert list(ref[col])==list(v[col])
        print(k,v.query('lap==3').one.sum(),v.fire.sum(),v['next'].sum(),v.learn.sum())
    assert len(pd.read_csv('madang.csv'))==4
    assert pd.read_csv('wrapper.csv').same.sum()==4
