import pandas as pd
import numpy as np
from math import factorial
def save(x,name):pd.DataFrame(x).to_csv(name+'.csv',index=False,float_format='%.9g')
d=pd.read_csv('runs.csv')
rows=[]
for (w,k,a),z in d.groupby(['world','k','arm']):
    cap=(z.N*(z.N-1)*z['T']).sum()
    g=z.g.sum()/cap;f=z.f.sum()/cap
    h=z.hitG.sum();p=z.candG.sum()
    rows.append(dict(world=w,k=k,arm=a,g=g,f=f,W=z.w.sum(),used=z.reads.sum()/z.f.sum(),birth=z.birth.sum(),
        candidates=p,hits=h,precision=h/p,recall=h/z.truth.sum(),false=p-h,half=(z.half>0).sum(),ninety=(z.ninety>0).sum(),
        deltaW=z.dW.sum(),deltaG=z.dG.sum(),songsG=(z.dG>0).sum(),alive=(z.F64>0).sum(),birth64=z.birth64.sum(),late64=(z.lastBirth>32).sum()))
save(rows,'summary')
x=pd.read_csv('forks.csv')
z=[]
for (w,k),v in x.groupby(['world','k']):
    m=v[v.hidden==v.paths]
    c=v.groupby(['id','t'])
    assert (c.mult.sum()==c.edges.first().map(factorial)).all()
    assert (c.dW0.min()==0).all() and len(m)==c.ngroups
    y=m[m.gap>0]
    z.append(dict(world=w,k=k,n=len(m),orders=v.mult.sum(),change=(m.dW0>0).sum(),dW=m.dW0.sum(),dP=m.dP0.sum(),
        permChange=v[v.dW0>0].mult.sum(),valid=len(y),sensitiveValid=(y.dW0>0).sum(),
        **{j:(y[j]>0).sum() for j in 'dWpre dGpre dH dWpost dGpost dWnext dGnext'.split()},
        branchG=(m.gTicks>0).sum(),persist=(m['last']==64).sum()))
save(z,'local')
