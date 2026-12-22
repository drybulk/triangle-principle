import pandas as pd
import numpy as np
def save(x,n):x.to_csv(n+'.csv',index=False,float_format='%.9g')

s=pd.read_csv('score.csv')
t=pd.read_csv('tail.csv')
v=pd.read_csv('origin.csv')
c=pd.read_csv('cross.csv')
key=['mode','k']
x=s.groupby(key+['set','part'],as_index=False).sum(numeric_only=True).drop(columns='song')
x['precision']=x.h/x.n;x['recall']=x.h/x.truth;x['lift']=x.h/x.expected;x['F1']=2*x.h/(x.n+x.truth)
save(x,'metrics')
a=v[v.arm=='merged'].groupby(key+['cls'],as_index=False).sum().drop(columns=['arm','song','cap'])
for k in ['W','pivot','direct','born','G','F']:a[k+'frac']=a[k]/a.groupby(key)[k].transform('sum')
save(a,'lineage')
b=c.groupby(key+['set','part'],as_index=False).sum(numeric_only=True).drop(columns='song')
b['diff']=b.own-b.swap
assert (b.pairs==13245).all()
save(b,'branch')
assert list(b[(b.k==8)&(b['set']=='P')&(b.part=='merged')]['diff'])==[-2165,-1330]
z=pd.read_csv('../034/raw.csv')
for m,mode in [(1,'G3'),(2,'XOR')]:
 for j in 'GF':
    u=s[(s.k==8)&(s['mode']==mode)&(s['set']==j)&(s.part=='merged')].set_index('song')
    r=z[(z['mode']==m)&(z.m==0)&(z.arm=='cold')&(z.rep==0)&(z['read']==j)].set_index('song')
    assert (u.n==r.n).all() and (u.h==r.h).all() and np.allclose(u.expected,r.expected)
for j in ['n','h','expected']:
 d=x.pivot(index=key+['set'],columns='part',values=j)
 assert np.allclose(d.merged,d.pure+d.mixed+d.dual)
 assert np.allclose(d.merged,d.both+d.plus) and np.allclose(d.split,d.both+d.minus)
rows=[]
for idx,d in t.groupby(key+['arm']):
 rows.append(dict(zip(key+['arm'],idx),active=(d.F64>0).sum(),silent=(d.F64==0).sum(),fixed=((d.period==1)&(d.F64>0)).sum(),cycles=(d.period>1).sum(),unknown=(d.period==0).sum(),maxPeriod=d.period.max(),birth64=d.birth64.sum(),late=d.lateBirth.sum(),turnover=(d.cycleBirth>0).sum(),**{j:d[j].sum() for j in ['G64','pure64','mixed64','dual64']}))
save(pd.DataFrame(rows),'survival')
p=s[(s.part.isin(['merged','split']))&(s['set']=='G')].copy()
p['F1']=2*p.h/(p.n+p.truth)
p=p.pivot(index=key+['song'],columns='part',values='F1')
p['delta']=p.merged-p.split
save(p.reset_index(),'paired')
print(p.groupby(level=key).delta.agg(['mean',lambda v:(v>0).sum(),lambda v:(v<0).sum()]))
q=pd.read_csv('conditional.csv')
q['block']=q.groupby(key+['set','song']).cumcount()
u=q.groupby(key+['set','block'],as_index=False).sum(numeric_only=True)
u['lift']=u.h/u.expected
u['Dfree']=u.ownBoth-u.swapBoth;u['Dmask']=u.ownOne-u.swapOne
for _,r in u[u.block==0].iterrows():
    v=b[(b['mode']==r['mode'])&(b.k==r.k)&(b['set']==r['set'])&(b.part=='plus')].iloc[0]
    assert v['diff']==r.Dfree+r.Dmask
save(u,'adjusted')
v=pd.read_csv('voice.csv')
r=v.groupby(key+['type'],as_index=False).sum(numeric_only=True)
for k in ['mg','sg','mf','sf']:r[k+'density']=r[k]/r.cap
r['liftSame']=r.same/r.expSame
r['liftOther']=r.other/(r.exp-r.expSame)
save(r,'voice_summary')
