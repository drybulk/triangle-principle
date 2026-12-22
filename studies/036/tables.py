import pandas as pd
import numpy as np
from worlds import LENGTH
def save(x,file):
    x.to_csv(file+'.csv',index=False,float_format='%.8g')
def load():
    d=pd.read_csv('events.csv',keep_default_na=False,dtype={k:str for k in 'abc'})
    d['main']=d.L==d.world.map(LENGTH)
    return d
base=['world','L','type']
def stats(r):
    u=r[r.newer>=0];counts=r.direction.value_counts()
    out=dict(n=len(r),ac=counts.get('ac',0),ca=counts.get('ca',0),both=counts.get('both',0),none=counts.get('none',0),
             newer=u.newer.sum(),signed=len(u),rate=u.newer.mean(),closure=(r.direction!='none').mean())
    for k in ['ac','ca','both']:
        v=r.loc[r.direction==k,'delay']
        out[k+'Median']=v.median();out[k+'Mean']=v.mean()
    return out
def table(d,k):
    return pd.DataFrame([{**dict(zip(k,a)),**stats(r)} for a,r in d.groupby(k)])
def match(d,keys,fn):
    allrows=[];detail=[]
    for idx,r in d.groupby(base):
        q=r[r.order!=0].copy()
        for k in ['ca','ac']:q[k]=(q.direction==k).astype(int)
        q['n']=1
        a=q.groupby(keys+['order'])[['n','ca','ac']].sum().unstack(fill_value=0)
        z=pd.DataFrame({k+str(o):a[k,o] for k in ['n','ca','ac'] for o in [1,2]})
        z=z[(z.n1>0)&(z.n2>0)]
        v=z.copy()
        v['score']=(v.ca1-v.ac1)/v.n1-(v.ca2-v.ac2)/v.n2
        v['delta']=v.ca1/(v.ca1+v.ac1)-v.ca2/(v.ca2+v.ac2)
        g=v.delta.dropna()
        out=dict(zip(base,idx))
        allrows.append(dict(**out,eligible=len(z),bothClose=len(g),pos=(g>0).sum(),neg=(g<0).sum(),tie=(g==0).sum(),mean=g.mean(),
            allScore=v.score.mean(),hasAny=((v.ca1+v.ca2+v.ac1+v.ac2)>0).sum()))
        detail.append(v[v.delta.notna()].reset_index().assign(**out))
    save(pd.DataFrame(allrows),fn)
    if fn=='match':save(pd.concat(detail,ignore_index=True),'matched_groups')
def tables():
    d=load();v=d[d.main];q=v[v.order!=0]
    save(table(d,base+['order']),'orientation')
    save(table(q,['world','id','type']),'units')
    masks={'ordered':q,'first':q[q['first']==1],'noReverse':q[q.clean==1],
           'afterNext':q[q.immediate==0],'immediate':q[q.immediate==1],
           'noSpace':q[(q.world=='text')&~q[list('abc')].eq('0').any(axis=1)]}
    save(pd.concat([table(x,base).assign(group=y) for y,x in masks.items()]),'subsets')
    match(d,['id','a','b','c'],'match')
    match(d[d.clean==1],['id','a','b','c'],'cleanmatch')
    match(d[d.world=='bach'],['a','b','c'],'pool')
    match(d,['id','a','b','c','lag'],'gap')
    lag=v[v.direction!='none']
    z=lag.groupby(base+['order','direction','delay']).size().reset_index(name='n')
    save(z,'delays')
if __name__=='__main__':tables()
