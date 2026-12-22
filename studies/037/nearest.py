"""Nearest age pairs, no artificial bin boundaries. Same step count."""
from match import *
out=[]
for w,d in datasets():
    if w not in ['piano','liszt','schubert']:continue
    k=base+['steps']
    y=d[d.r!=3].groupby(k+['age','r'])[['hit','late']].mean().reset_index()
    q=y[y.r==1].merge(y[y.r==2],on=k,suffixes=('1','2'))
    q['gap']=(q.age1-q.age2).abs()
    q=q[q.gap==q.groupby(k).gap.transform('min')]
    z=q.groupby(k)[['gap','hit1','hit2','late1','late2']].mean().reset_index()
    for tol in (0,2,6,12,24,48):
        a=z[z.gap<=tol]
        u=a.hit1-a.hit2
        out.append(dict(world=w,tol=tol,n=len(a),win=(u>0).sum(),loss=(u<0).sum(),gap=a.gap.mean(),hit1=a.hit1.mean(),hit2=a.hit2.mean(),diff=u.mean(),late=(a.late1-a.late2).mean()))
save(out,'nearest')
