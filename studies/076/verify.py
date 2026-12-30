import pandas as pd
t,a,r,b,e=[pd.read_csv(k+'.csv') for k in ['test','audit','reverse','probe','events']]
for table,name in [(t,'test'),(a,'audit'),(r,'reverse')]:
    orig=pd.read_csv('../075/'+name+'.csv').query('rule in [3,4]')
    if name=='audit':orig=orig.query('slots==9')
    if name=='reverse':orig=orig.query('world in [2,5,6]')
    pd.testing.assert_frame_equal(orig.reset_index(drop=True),table.loc[table.rule<10,orig.columns].reset_index(drop=True))
assert not a.damage.any() and not a.query('rule<10').retired.any()
assert a.query('rule>10').groupby('rule').retired.sum().min()>0
assert not e.immediateDiff.any()
d=a.query('arm==1').groupby(['world','rule']).sum().drop(columns=['arm','slots','seed'])
d['both']=a.groupby(['world','rule','seed']).last4.min().groupby(level=[0,1]).sum()
d.to_csv('summary.csv')
b=b.groupby(['world','r']).sum().drop(columns='seed')
assert ((b.fp+b.fn).values==d.loc[[0,2,5]].tailMistakes.values).all()
b.to_csv('pressure.csv')
u=t.query('arm==2')
df=t.query('arm==1').groupby(['scene','rule'])[['matched','strong','cut','full','exact','wNeed','freed','isolated','exactPair']].sum()
df.join(u.assign(bothStart=u.startRoles==9,has00=u.startRoles%2).groupby(['scene','rule'])[['keptSlots','bothStart','has00','keep00']].sum()).to_csv('regression.csv')
assert r.query('arm==2').wasRejected.min()==1
r.query('arm==2').groupby(['world','rule'])[['finalDirect','finalCut','anyCut','cutCells','wOK','wCut','bothLast4','full']].sum().to_csv('direct.csv')
print('OK')
