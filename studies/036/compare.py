from tables import *
def nulls():
    frames=[]
    for n in LENGTH:
        f=pd.read_csv('trials_'+n+'.csv');frames.append(f)
    df=pd.concat(frames)
    df['rate']=df.q/df.h;df['closure']=df.h/df.n;df['delayed']=df.qlate/df.late
    df['contrast']=df.ca1/df.one-df.ca2/df.two
    df['pairDelta']=df.delta/df.paired
    df['noSpace']=df.qns/df.ns
    out=[]
    for (w,k),v in df.groupby(['world','type']):
        r=v[v['mode']=='real'].iloc[0]
        for m,x in v[v['mode']!='real'].groupby('mode'):
            for key in ['rate','closure','delayed','contrast','pairDelta','noSpace','paired']:
                if np.isnan(r[key]):continue
                y=x[key].dropna()
                out.append(dict(world=w,type=k,mode=m,metric=key,obs=r[key],valid=len(y),avg=y.mean(),lo=y.quantile(.025),hi=y.quantile(.975),ge=(y>=r[key]).sum(),le=(y<=r[key]).sum()))
    save(pd.DataFrame(out),'nulls')
def scores():
    d=load();d=d[d.main&(d.order!=0)]
    d['ca']=(d.direction=='ca').astype(int)
    d['ac']=(d.direction=='ac').astype(int)
    rows=[]
    for (w,k),v in d.groupby(['world','type']):
        q=v[v.newer>=0]
        x=q.groupby('id').newer.mean()
        a=q[q.order==1].groupby('id').ca.mean()
        b=q[q.order==2].groupby('id').ca.mean()
        for name,u in [('rate',x-.5),('contrast',(a-b).dropna())]:
            rows.append(dict(world=w,type=k,metric=name,n=len(u),pos=(u>0).sum(),tie=(u==0).sum(),neg=(u<0).sum(),mean=u.mean()))
    save(pd.DataFrame(rows),'signs')
    agg=[]
    for (w,k),x in d[d.newer>=0].groupby(['world','type']):
        x=x.copy();x['closeT']=x.t+x.delay
        x['src']=x.a.where(x.direction=='ac',x.c)
        x['dst']=x.c.where(x.direction=='ac',x.a)
        z=x.groupby(['id','src','dst','closeT']).newer.agg(['mean','size'])
        agg.append(dict(world=w,type=k,n=len(x),unique=len(z),rate=x.newer.mean(),reweighted=z['mean'].mean()))
    save(pd.DataFrame(agg),'unique')
if __name__=='__main__':nulls();scores()
