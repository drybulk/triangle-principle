import pandas as pd
t,a,r,b,e=[pd.read_csv(k+'.csv') for k in ['test','audit','reverse','probe','loss']]
for table,name in [(t,'test'),(a,'audit'),(r,'reverse'),(b,'probe')]:
    orig=pd.read_csv('../076/'+name+'.csv')
    ids=table['r' if name=='probe' else 'rule']
    pd.testing.assert_frame_equal(orig,table.loc[ids<20,orig.columns].reset_index(drop=True))
assert (len(t),len(a),len(r),len(b))==(1728,2688,1728,576)
assert not a.damage.any() and not a.query('rule<10').retired.any()
assert a.query('rule>10').groupby('rule').retired.sum().min()>0
assert e.query("rule>=20").hits.min()>=2
assert e.query("rule>=30").sameParentNow.sum()==0
assert e.query("rule>=20 and rule<30").hits.max()==2
assert (e.groupby(['world','rule']).size()==b.groupby(['world','r']).validLost.sum().loc[lambda x:x>0].rename_axis(['world','rule'])).all()
assert (e.query('width==1').groupby(['world','rule']).size()==b.groupby(['world','r']).singleLost.sum().loc[lambda x:x>0].rename_axis(['world','rule'])).all()
e.groupby(['rule','world','seed','t','child','childSet','hits','first','skippedNeg','jFirst','jNow','nextWrong','prevented','caused']).agg(parents=('parent','size'),firms=('firmParent','sum'),jointNow=('sameParentNow','sum')).to_csv('incidents.csv')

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
r.assign(joint=r.finalCut*r.bothLast4).query('arm==2').groupby(['world','rule'])[['finalDirect','finalCut','anyCut','cutCells','wOK','wCut','bothLast4','joint','full']].sum().to_csv('direct.csv')
print('OK')
