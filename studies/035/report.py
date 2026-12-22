import pandas as pd,numpy as np
df=pd.read_csv('details.csv')
ids=['song','t','u']
keys=['mode','pass']
reads='P L R U G F Copy Rev'.split()
for k in reads:df[k]=df[k+'own']-df[k+'cross']
assert not df.loc[df.same==1,reads].any().any()
assert df.groupby(keys).size().eq(13447).all()
df['fixed']=df.groupby(['mode']+ids).dG.transform('max').eq(0)
df['fixedNear']=df.groupby(['mode']+ids).dG.transform('max').le(.05)
df['common']=df.groupby(ids).dG.transform('max').eq(0)
df['both']=df.dG.eq(0)&df.dCopy.eq(0)
df['novote']=df.Copy.eq(0)&df.Rev.eq(0)
def write(rows,name):pd.DataFrame(rows).to_csv(name+'.csv',index=False,float_format='%.9g')
if __name__=='__main__':
    rows=[];sep=[];effects=[];change=[]
    def ci(a):
        a=np.array(a,float)
        if len(a)<2:return (np.nan,np.nan)
        sim=np.random.default_rng(35).choice(a,size=(10000,len(a))).mean(axis=1)
        return np.quantile(sim,[.025,.975])
    for (m,p),d in df.groupby(keys):
        for label,mask in dict(all=d.t>0,far=d.far==1,exact=d.exact==1,recent=d.recent==1,copy=d.dCopy==0,G=d.dG==0,near=d.dG<=.05,both=d.both,fixed=d.fixed,fixedNear=d.fixedNear,common=d.common,novote=d.novote).items():
            a=d[mask&(d.same==0)];b=d[mask&(d.same==1)]
            idx=dict(mode=m,listen=p,group=label)
            for k in reads:
                v=a[k]
                rows.append(dict(**idx,read=k,n=len(a),songs=a.song.nunique(),own=a[k+'own'].sum(),cross=a[k+'cross'].sum(),win=(v>0).sum(),tie=(v==0).sum(),loss=(v<0).sum(),avg=v.mean(),D=v.sum()))
            for k in ['dW','dG','dCopy','dF','dP','dUsed']:
                dif=(a.groupby('song')[k].mean()-b.groupby('song')[k].mean()).dropna()
                l,h=ci(dif)
                sep.append(dict(**idx,read=k,diffN=len(a),equalN=len(b),diff=a[k].mean(),equal=b[k].mean(),gap=a[k].mean()-b[k].mean(),songs=len(dif),within=dif.mean(),lo=l,hi=h))
            for k in ['zero','Copy','Rev','G','F']:
                z=a.P-(a[k] if k!='zero' else 0)
                x=z.groupby(a.song).mean()
                l,h=ci(x)
                effects.append(dict(**idx,vs=k,songs=len(x),positive=(x>0).sum(),negative=(x<0).sum(),avg=x.mean(),lo=l,hi=h))
    for m,x in df[df.same==0].groupby('mode'):
        for label,y in [('all',x),('fixed',x[x.fixed]),('fixedNear',x[x.fixedNear]),('exact',x[x.exact==1])]:
            for k in ['P','U','F','G','dW']:
                mat=y.pivot(index=ids,columns='pass',values=k)
                if not len(mat):continue
                for p in (2,3):
                    delta=mat[p]-mat[1];v=delta.groupby(level=0).mean()
                    l,h=ci(v)
                    change.append(dict(mode=m,group=label,read=k,to=p,n=len(delta),gain=(delta>0).sum(),loss=(delta<0).sum(),songs=len(v),avg=v.mean(),lo=l,hi=h))
    for a,n in [(rows,'cross'),(sep,'distance'),(effects,'effect'),(change,'change')]:write(a,n)
    df[df.dG.eq(0)&df.same.eq(0)&df.P.ne(0)].to_csv('selected.csv',index=False)
