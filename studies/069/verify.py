import pandas as pd,sys
d=pd.read_csv('runs.csv')
assert len(open('core.hpp').readlines())==73
a=pd.read_csv('audit.csv')
assert (a.eligible==a.blocked+a.promoted).all()
assert (a.internal-a.spoiled+a.rescued==a.actual).all()
base=pd.read_csv('../068/parity.csv').query('k==3 and flip==1')
keys=['mode','law','bi','seed','half']
old=d.query('k==0 and arm<=1 and law!="sufficient"')
z=old.merge(base,on=keys,validate='1:1')
assert len(z)==384
for col in 'exact best up down readC cut peak mixed fire'.split():assert z[col+'_x'].equals(z[col+'_y'])
tot=old.groupby(keys[:3])[['exact','up']].sum().reset_index().merge(a,on=keys[:3])
assert (tot.exact==tot.actual).all() and (tot.up==tot.promoted).all()
s=d.groupby(['law','bi','k','arm'])
v=s['n exact bothC bothExact up down readC cut cutGood old downOld released keep00 keepBoth mixed fire pass'.split()].sum()
v['minBest']=s.best.min();v['maxBest']=s.best.max();v['peak']=s.peak.max()
v.to_csv('summary.csv')
b=d.query('law=="sufficient" and k==3')
for bi in [0,1]:
 h=b.query('bi==@bi and arm==2')
 r=b.query('bi==@bi and arm==1')
 assert len(h)==len(r)==48 and (h.keepBoth==96).all() and (h.exact==96).all()
 assert (r.downOld==2).all() and r['pass'].sum()==46 and (r.best>=4).all()
 assert set(r.query('released!=2').seed)=={11} and (r.query('seed==11').free00==0).all()
t=pd.read_csv('trace.csv')
a=t.groupby('arm')
print(a.size())
for arm,x in a: print(arm,'native',sum(x.table==x.goal),'cut D',sum(x.onlyC==x.goal),'cut C',sum(x.onlyD==x.goal))
g=pd.read_csv('guard.csv')
assert g.rollback.sum()==36864 and g.null.sum()==512 and g.allocs.sum()==0
assert g[['split','priority','sufficient']].min().min()>0
b=pd.read_csv('blind.csv')
assert len(b)==96 and b.identical.sum()==96 and b.rolesLost.sum()==96 and not b.visibleLost.sum()
f=pd.read_csv('slot.csv')
assert sorted(f.query('preFree==1 and postFree==0 and match==1').t)==[41,41,51,51,58,58]
if 'full' in sys.argv:
 m=pd.read_csv('music.csv')
 ref=pd.read_csv('../068/music.csv').query('k==0')
 for k in range(3):
  w=m.query('k==@k')
  assert len(w)==180
  for c in 'song lap n h one full external'.split():assert list(w[c])==list(ref[c])
  print(k,w.query('lap==3').one.sum(),w.fire.sum(),w['next'].sum(),w.learn.sum())
 assert len(pd.read_csv('madang.csv'))==4 and pd.read_csv('wrapper.csv').same.sum()==4
 c=pd.read_csv('compact.csv')
 bundles=pd.read_csv('bundles.csv')
 assert len(c)==540 and len(bundles)==1440
 print(bundles.query('lap==3 and bi==1').groupby('k').sum().to_string())
