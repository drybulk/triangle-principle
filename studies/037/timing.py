from match import *
from scipy.stats import spearmanr

def timing():
    hazards=[]; lags=[];raw=[];controls=[]
    for w,d in datasets():
        L=int(d.L.iloc[0])
        q=d[d.r==1]
        for b,y in q.groupby('both'):
            for k,v in [('all',y),('ab',y[y.orient==1]),('ba',y[y.orient==2])]:
                raw.append(dict(world=w,both=b,kind=k,n=len(v),hit=v.hit.mean(),im=v.im.mean(),late=v.late.mean()))
                for m,u in [('all',v[v.hit==1]),('late',v[v.late==1])]:
                    if u.empty:continue
                    # Conditional on unit, preserve the two observed marginals separately.
                    n=eq=0;expect=0
                    for _,z in u.groupby('id'):
                        n+=len(z);eq+=int((z.lag==z.delay).sum())
                        expect+=(z.lag.value_counts()*z.delay.value_counts()).sum()/len(z)
                    rho=spearmanr(u.lag,u.delay).statistic if u.lag.nunique()>1 and u.delay.nunique()>1 else None
                    lags.append(dict(world=w,both=b,kind=k,which=m,n=n,rho=rho,equal=eq,expected=expect))
        for name in ['exact','three','threeBin','joint','scene']:
            x=match(d,designs[name],name.startswith('three'))
            for (b,r),y in x.groupby(['both','r']):
                for j in range(4):
                    lo=j*L//4;hi=(j+1)*L//4
                    risk=y.loc[(y.delay==0)|(y.delay>lo),'wt'].sum()
                    h=y.loc[(y.delay>lo)&(y.delay<=hi),'wt'].sum()
                    hazards.append(dict(world=w,mode=name,both=b,r=r,lo=lo,hi=hi,risk=risk,events=h,hazard=h/risk if risk else None))
        for name,subset in [('noSpace',d[~d[['a','b','c']].eq(0).any(axis=1)] if w=='text' else d),('ab',d[d.orient.isin([0,1])]),('ba',d[d.orient.isin([0,2])])]:
            if name=='noSpace' and w!='text':continue
            for mode in ['exact','joint','scene']:
                for a in stats(subset,designs[mode]):controls.append(dict(world=w,kind=name,mode=mode,**a))
    for a,k in [(hazards,'hazard'),(lags,'lag'),(raw,'raw'),(controls,'controls')]:save(a,k)
if __name__=='__main__':timing()
