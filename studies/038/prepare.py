from pathlib import Path
import sys
import pandas as pd
import numpy as np
from bisect import bisect_left
D=Path(__file__).resolve().parent
sys.path.insert(0,str(D.parent/'037'))
from sample import inputs,edges
def midi(a):
    if not isinstance(a,str):return a
    n=a.count(a[0])
    return (48-12*(n-1) if a[0].isupper() else 60+12*(n-1)) + dict(C=0,D=2,E=4,F=5,G=7,A=9,B=11)[a[0].upper()]+a.count('#')-a.count('-')
def enrich(w,i,L,t,x,z):
    ts=[-10**9]+t
    es=edges(w,x)
    pref=np.cumsum([len(u) for u in es])
    info={}
    for j in range(1,len(ts)):
        if ts[j]-L<ts[1] or ts[j]+L>ts[-1]:continue
        h=bisect_left(ts,ts[j]-L)
        notes=[midi(a) for row in x[h:j] for a in row if a!='rest']
        if not notes:notes=[-999]
        neighbors={}
        for u in es[h:j]:
            for a,b in u:
                neighbors.setdefault(a,set()).add(b);neighbors.setdefault(b,set()).add(a)
        info[ts[j]]=j,j-h,min(notes),max(notes),neighbors
    out=[]
    for t,a,b,c,r,age,steps,hit,delay,im in z[['t','a','b','c','r','age','steps','hit','delay','im']].itertuples(index=False,name=None):
        j,density,lo,hi,nb=info[t]
        ns=nb.get(a,set())
        assert (b in ns)==(r==1) and t-ts[j-steps]==age
        peers=frozenset(ns-{b})
        e={(a,c),(c,a)}
        k=next((u-j for u in range(j+1,min(j+5,len(ts))) if es[u]&e),0)
        if k:assert (ts[j+k]-t<=L)==bool(hit)
        else:assert not im
        out.append((density,lo,hi,peers,len(peers),pref[j]-pref[j-steps],int(k>1) if j+4<len(ts) else np.nan,
                    max(8*L,(ts[-1]-ts[1])/4),tuple(x[max(j-4,0):j]),int(midi(a))))
    y=z.copy()
    y[['density','lo','hi','peers','degree','volume','four','far','phrase','pitch']]=pd.DataFrame(out,index=y.index)
    return y
works=['bach','piano','liszt','schubert']
if __name__=='__main__':
    data={(w,i):(L,t,x) for w,i,L,t,x in inputs()}
    for w in works:
        d=pd.read_pickle(D.parent/'037'/(w+'.pkl'))
        d=pd.concat([enrich(w,i,*data[w,i],z) for i,z in d[d.r!=3].groupby('id')])
        d.to_pickle(w+'.pkl')
        print(w,len(d),flush=True)
