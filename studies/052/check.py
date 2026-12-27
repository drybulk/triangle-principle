import pandas as p
def read(n):return p.read_csv(n+'.csv',keep_default_na=False)
r=read('runs')
b=r[r.noise!='common'].copy()
assert len(b)==1296*12
for k in ['up','down','confirm','repeat','protected']:b[k+'On']=b[k]>0
fields=['clean','xy','added','contrast']+list(b.columns[11:])
s=b.groupby('arm')[fields].sum()
print(s.to_string())
s.to_csv('summary.csv')
b.groupby(['arm','lag'])[fields].sum().to_csv('lag.csv')
bg=read('bg');bg['runs']=1
nat=bg.groupby(['arm','noise','lag','bg'])[['runs']+fields[:4]].sum()
old=read('../051/natural').set_index(nat.index.names)
p.testing.assert_frame_equal(nat.loc[['cue','miss','absent']],old.loc[['cue','miss','absent']])
nat.to_csv('natural.csv')
r[r.clean+r.added+r.contrast>0].to_csv('passed.csv',index=False)
print(r[r.clean+r.added+r.contrast>0].groupby(['arm','noise','lag','interval','laps'])[fields[:4]].sum())
o=read('orders');ref=read('../050/order')
p.testing.assert_frame_equal(o[o.arm.isin(ref.arm)].reset_index(drop=True),ref)
o['base']=o.arm.str.extract('(cue|absent|miss)')
o=o.merge(ref[ref.repeat==1][['arm','first','clean']].rename(columns={'arm':'base','clean':'prev'}))
o['n']=1
out=o[o.repeat==0].groupby(['arm','prev'])[['n','clean','added','contrast']].sum()
out.to_csv('order.csv')
print(out)
assert not b[b.arm.str.endswith('C')].clean.any()
assert b[b.arm=='absentC'].added.sum()==4
m=read('mask')
print(m.groupby([m.lostNext!='',m.clean]).size())
a=read('rescue')
print(a.groupby(a.cuts.str.count(';')).clean.agg(['size','sum']))
assert a[a.clean==1].cuts.str.count(';').min()==4
