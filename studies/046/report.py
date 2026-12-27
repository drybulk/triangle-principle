import pandas as pd
d=pd.read_csv('delay.csv')
d['score']=.5+(d.hit-d.fp)/(2*d.n)
d['flipped']=1-d.score
d['wide']=d.wideOne/d.n
d['abstainZero']=d.score-.5*d['empty']/d.n
for name in ['stored','L','promote','hold','drop']:
    assert (d.groupby(['kind','policy','d'])[name].nunique()==1).all()
old=pd.read_csv('../045/delay.csv')
for r in d.query('policy in ["world","all"] and open==0 and d<=128 and kind in ["quiet","shared","burst"]').itertuples():
    s=old.query('start=="paths" and noise==@r.kind and delta==@r.d and arm==@r.policy').iloc[0]
    assert (r.hit,r.fp,r.pair,r.distinct)==(s.hit,s.falseHit,s.pair,s.distinct)
z=pd.read_csv('cycles.csv')
assert len(z)==512*7*2*2
z['allOK']=z.correct==z.period
z['anyOK']=z.correct>0
z['allFlip']=z.reverse==z.period
z['anyDiff']=z.distinct>0
z['steady']=z.period==1
z['score']=.5+z.margin/(4*z.period)
z['bothL']=z.L==2*z.period
Z=z.groupby(['kind','policy','open']).agg(dict(allOK='sum',anyOK='sum',allFlip='sum',anyDiff='sum',steady='sum',score='mean',bothL='sum',period='max',Wperiod='max',start='max'))
print(Z.to_string())
assert Z.loc[('burst','world',0),'anyOK']==0 and Z.loc[('burst','world',0),'anyDiff']==12
Z.to_csv('tail.csv')
s=d.query('kind=="shared"')
print(s.pivot(index='d',columns=['policy','open'],values='score').round(4).to_string())
d.to_csv('scores.csv',index=False)
c=pd.read_csv('control.csv').set_index(['policy','test'])
for k in ['pin','replace']:
    for t in ['hide','skip','late']:
        assert c.loc[(k,t),'hold']==0 and c.loc[(k,t),'hit']==0
    for t in ['once','same','gap']:
        assert c.loc[(k,t),'hold']>0 and c.loc[(k,t),'pair']==1
    for t in ['switch','back']:
        assert c.loc[(k,t),'pair']==int(k=='replace')
assert (z.period%z.Wperiod==0).all()
assert (d.query('open==1').stored==d.query('open==1').hit).all()
for kind in ['shared','quiet','free','burst','freeBurst']:
    subset=d.query('kind==@kind and d<=129')
    for v in ['hit','fp','pair','L','stored']:
        assert (subset.query("policy=='pin'")[v].values==subset.query("policy=='ttl128'")[v].values).all()
col=pd.read_csv('collision.csv')
for r in col.query('policy in ["pin","replace"]').itertuples():
    assert r.pair==int(r.pulse>3)
    assert r.firstEqual==(r.pulse if r.pulse<=3 else -1)
