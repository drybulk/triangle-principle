import pandas as p
r=p.read_csv('trace.csv')
c=p.read_csv('counter.csv')
def table(r):
    r=r.copy()
    vel=r.sensor&4095
    assert (vel>0).all() and not (vel&r.cancel).any() and ((vel&r.swap)==vel).all()
    r["audioDiff"]=(r.sensor&~4095)!=(r.cancel&~4095)
    aud=r.sensor&r.cancel&~4095
    r['n']=1
    r['audio']=aud!=0
    r['flip']=(aud&~r.swap)!=0
    for m in ['G','L','W','P','added','contrast']:
        r[m+'v']=(r[m]&vel)>0
        r[m+'s']=(r[m]&aud)>0
        r[m+'only']=r[m]==vel
        r[m+'flip']=(r[m]&aud&~r.swap)>0
    r['full']=r.P==r.sensor
    r['offV']=r.offP&vel>0
    return r
r=table(r)
from pathlib import Path
base=Path('../../050/field')
assert len(r)==18*512
assert len(c)==29*256 and not c.isna().any().any()
m=r.groupby(['policy','arm'])[list(r.columns[18:])+['tie']].sum()
m.to_csv('metrics.csv')
old=p.read_csv(base/'metrics.csv').query('policy=="sole"').set_index(['policy','arm'])
p.testing.assert_frame_equal(m.loc[old.index],old)
c['n']=1
for col in ['L','Re','G128','L128','W']:
    x=c['idle'+col]-c['mask'+col]
    c[col+'Plus']=x>0;c[col+'Minus']=x<0
old=p.read_csv(base/'cancel.csv').query('policy=="sole"').set_index(['policy','arm','preG','preL'])
g=c[c.scope=='full'].groupby(old.index.names)[list(old.columns)].sum()
p.testing.assert_frame_equal(g.loc[old.index],old)
old=p.read_csv(base/'switched.csv')
q=c[(c.scope=='full')&(c.idleL!=c.maskL)&c.arm.isin(list(old.arm.unique()))]
p.testing.assert_frame_equal(q[old.columns].reset_index(drop=True),old)
c['kept']=c.idleL*c.preL
c['released']=c.idleW*(1-c.idleL128)
c['freshRead']=c.idleW*c.LPlus
c['freshInt']=c.internal*c.LPlus
c['back']=c.idleW*c.preL
c['never']=c.idleW*(1-c.preL)*(1-c.LPlus)
c['newRead']=0
c['lostRead']=0
c['plusWv']=0
c['minusWv']=0
for (scope,arm),v in c.groupby(['scope','arm']):
    orig=next(a for a in m.index.get_level_values('arm') if arm.startswith(a) and a in ('cue','miss','absent','sole','hit','pin','ttl128'))
    b=c[(c.arm==orig)&(c.scope=='full')]
    assert v[['seed','k','u','x']].reset_index(drop=True).equals(b[['seed','k','u','x']].reset_index(drop=True))
    for k,l,h in [('idleW','newRead','lostRead'),('idleWV','plusWv','minusWv')]:
        delta=v[k].values-b[k].values
        c.loc[v.index,l]=(delta>0).astype(int)
        c.loc[v.index,h]=(delta<0).astype(int)
agg=c.groupby(['scope','arm'])['n preG preL kept LPlus LMinus freshInt idleG128 idleL128 idleW maskW freshRead back never newRead lostRead idleWV plusWv minusWv'.split()].sum()
agg.to_csv('cancel.csv')
print(agg.drop(columns=['n','preG']).to_string())
print(m[['Wv','Ws','Pv','Ponly','addedonly','contrastonly']].to_string())
cases=[]
for a in ['hit','sole','absent']:
    b=c[(c.arm==a)&(c.idleL>c.maskL)]
    v=c[c.arm.str.startswith(a)].merge(b[['seed','k','u','x']],on=['seed','k','u','x'])
    cases.append(v[['arm','scope','seed','k','u','x','preL','internal','idleL','idleW','idleWV','idleG128']])
cases=p.concat(cases)
cases.to_csv('cases.csv',index=False)
assert cases[cases.arm.isin(['hitStrict','soleStrict','absentI'])][['idleL','idleW']].sum().sum()==0
