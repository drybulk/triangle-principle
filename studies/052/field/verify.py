import pandas as p
r=p.read_csv("trace.csv")
c=p.read_csv("counter.csv")
b=p.read_csv("cuts.csv")
assert len(r)==15*512 and len(c)==15*256
keys=['seed','k','u','x']
m=r.groupby('arm')[list(r.columns[3:])].sum()
for label in ['W128','maskW','onOnlyW','offOnlyW']:
    c[label+'Lost']=(c.W128>c[label]).astype(int)
    c[label+'Gain']=(c.W128<c[label]).astype(int)
c['fresh']=c.idle>c['mask']
c['fall']=c.idle<c['mask']
q=c.groupby('arm')[list(c.columns[5:])].sum()
for a in ['pin','ttl128','cue','miss','absent','absentI']:
    ref=p.read_csv('../../051/field/metrics.csv').set_index('arm').loc[a]
    old=p.read_csv('../../051/field/cancel.csv').query('scope=="full"').set_index('arm').loc[a]
    for x in m.columns[:6]:assert m.loc[a,x]==ref[x],x
    for x,y in [('pre','preL'),('fresh','LPlus'),('fall','LMinus'),('maskW','maskW'),('W128','idleW'),('L128','idleL128')]:
        assert q.loc[a,x]==old[y],x
m.to_csv('metrics.csv');q.to_csv('cancel.csv')
print(m.to_string())
print(q[['pre','fresh','fall','L128','W128','maskW','onOnlyW','offOnlyW','P128']].to_string())
f=c[c.arm=='absentI']
for j,l in [(0,'W128'),(1,'maskW')]:
    assert set(map(tuple,b[b.masked==j][keys].values))==set(map(tuple,f[f[l]==1][keys].values))
for l in ['lost','gain']:b[l+'Any']=b[l]>0
b['n']=1
fields=['n','lostAny','gainAny','audioLost','linkLost','motorLost','lostW128','lostP128']
g=b.groupby(['masked','kind'])[fields].sum()
print(g.to_string())
g.to_csv('mask.csv')
print(f[['W128','maskW','onOnlyW','offOnlyW']].value_counts())
d=f[(f.W128+f.maskW+f.onOnlyW+f.offOnlyW)>0].copy()
d.to_csv('residual.csv',index=False)
print(b[b.kind=='history'].groupby(['masked','lostAny'])[fields].sum().to_string())
assert len(f)==256
assert (f.W128&f.maskW).sum()==1
for name,v in b.groupby('masked'):
    for s,z in v.groupby(['seed','k']):
        assert len(z[z.kind=='query'])==1
        assert len(z[z.kind=='on'])==len(z[z.kind=='off'])==1-name
b[b.kind!='history'].to_csv('effects.csv',index=False)
