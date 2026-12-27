import pandas as pd
r=pd.read_csv('probes.csv',keep_default_na=False)
keys=list(r.columns[:6])
cols=['clean','xy','added','contrast']
r['runs']=1
nat=r.groupby(['arm','noise','lag','bg'])[['runs']+cols].sum()
old=pd.read_csv('../049/natural.csv',keep_default_na=False).set_index(nat.index.names)
pd.testing.assert_frame_equal(old,nat.loc[old.index])
nat.to_csv('natural.csv')
z=r.groupby(keys).min().reset_index()
assert len(z)==9*1728
for j in ['up','down','blocked','cut']: z[j+'On']=(z[j]>0).astype(int)
metrics=cols+list(z.columns[14:])
z.groupby(['arm','noise','lag'])[metrics].sum().to_csv('lag.csv')
z=z[z.noise!='common']
t=z.groupby('arm')[metrics].sum()
print(t.to_string())
t.to_csv('summary.csv')
print(z[z[cols].any(axis=1)].groupby(['arm','noise','lag','interval','laps'])[cols].sum())
case=pd.read_csv('case.csv',keep_default_na=False)
passed=z[z.clean==1]
assert len(passed)==len(case[case.cut=="base"].merge(passed,on=keys))==16
assert len(case)==212 and (case.post128==(case.passPhases==case.period)).all()
assert (passed.added & passed.contrast).all()
