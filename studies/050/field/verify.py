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
assert len(r)==(32+24)*16*7
assert len(c)==r.audio.sum()
r.groupby(['policy','arm'])[list(r.columns[18:])+['tie']].sum().to_csv('metrics.csv')
v=r[r.policy=='sole']
print(v.groupby('arm')[['n','tie','audio','audioDiff','flip','Wv','Ws','Wflip','Pv','Ps','Ponly','full','addedonly','contrastonly','up','down']].sum().to_string())
v.groupby(['arm','gap'])[list(r.columns[18:])].sum().to_csv('gaps.csv')
print(r[(r.arm==r.policy)&(r.seed<8)].groupby('arm')[['n','tie','audio','Wv','Ws','Pv','Ps','Ponly','addedonly','contrastonly']].sum())
c['n']=1
for col in ['L','Re','G128','L128','W']:
    x=c['idle'+col]-c['mask'+col]
    c[col+'Plus']=x>0;c[col+'Minus']=x<0
c.groupby(['policy','arm','preG','preL'])[list(c.columns[9:])].sum().to_csv('cancel.csv')
a=c[c.policy=='sole']
print(a.groupby('arm')[['n','preG','preL','preW','idleL','idleRe','maskRe','RePlus','ReMinus','idleG128','maskG128','idleL128','idleW','maskW']].sum().to_string())
print(a[a.preL==1].groupby('arm')[['n','idleL','maskL','idleL128','maskL128','idleW','maskW']].sum())
e=a[a.idleL!=a.maskL].copy()
e.to_csv('switched.csv',index=False)
print(e.groupby(['arm','idleL','internal'])[['cutL','cutW','idleW']].sum())
assert (a.loc[a.arm.isin(['hit','sole']) & (a.preL==1),'idleL']==1).all()
assert not c.isna().any().any()
