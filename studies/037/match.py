import pandas as pd,numpy as np
from pathlib import Path
base=['id','row','b','c','a','both']
scene=['id','t','b','c','both']
def match(d,keys,third=False):
    # Average within arm within stratum, count each stratum once.
    x=d[d.r!=3].copy()
    k=keys+['r']
    x['cnt']=x.groupby(k).t.transform('size')
    x['arms']=x.groupby(keys).r.transform('nunique')
    x=x[x.arms==2].copy()
    x['g']=x.groupby(keys).ngroup()
    if third:
        z=x[base+['g']].drop_duplicates()
        y=d[d.r==3].merge(z,on=base)
        y['cnt']=y.groupby('g').t.transform('size')
        x=pd.concat([x[x.g.isin(y.g)],y],ignore_index=True)
    x['wt']=1/x.cnt
    return x

def wtq(x):
    v=x[x.hit==1].sort_values('delay')
    if v.empty:return [None]*3
    return v.delay.values[np.searchsorted(v.wt.cumsum(),v.wt.sum()*np.array([.25,.5,.75]))]

def stats(d,keys,third=False):
    x=match(d,keys,third)
    for side in ['one','both']:
        v=x[x.both==int(side=='both')]
        a=dict(side=side,n=v.g.nunique(),units=v.id.nunique())
        if not v.empty:
            q=v.assign(h=v.hit*v.wt).groupby(['g','r']).h.sum().unstack()
            delta=q[1]-q[2]
            a.update(win=(delta>1e-10).sum(),loss=(delta< -1e-10).sum(),diff=delta.mean())
            for r,y in v.groupby('r'):
                assert abs(y.wt.sum()-a['n'])<1e-6
                for h in ['hit','im','late','age','steps']:
                    a[h+str(r)]=np.average(y[h],weights=y.wt)
                for key,val in zip(['q25','med','q75'],wtq(y)):a[key+str(r)]=val
            a['diffLate']=a['late1']-a['late2']
        yield a

designs={'unadjusted':base,'exact':base+['age'],'three':base+['age'],'bin':base+['bin'],'threeBin':base+['bin'],
         'step':base+['steps'],'joint':base+['steps','bin'],'scene':scene+['age'],'sceneBin':scene+['bin'],'sceneJoint':scene+['bin','steps']}
def datasets():
    for w in ['bach','piano','liszt','schubert','text']:
        yield w,pd.read_pickle(w+'.pkl')
def save(rows,name):pd.DataFrame(rows).to_csv(name+'.csv',index=False,float_format='%.8g')
if __name__=='__main__':
    out=[];details=[]
    for w,d in datasets():
        for m,k in designs.items():
            for r in stats(d,k,m.startswith('three')):out.append(dict(world=w,mode=m,**r))
        for m in ('exact','joint','sceneJoint'):
            x=match(d,designs[m])
            for (i,b),v in x.groupby(['id','both']):
                q=v.assign(h=v.hit*v.wt).groupby(['g','r']).h.sum().unstack()
                details.append(dict(world=w,mode=m,id=i,both=b,n=len(q),diff=(q[1]-q[2]).mean()))
    save(out,'matched');save(details,'units')
