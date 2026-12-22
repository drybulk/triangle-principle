"""Decompose completions by how many actual transitions they required."""
from compare38 import *
from bisect import bisect_right
def future(w,i,L,t,x,z):
    ts=[-10**9]+t
    es=edges(w,x)
    results=[]
    for u,a,c,delay in z[['t','a','c','delay']].itertuples(index=False,name=None):
        j=bisect_left(ts,u);end=bisect_right(ts,u+L)
        pair={(a,c),(c,a)}
        f=next((h for h in range(j+1,end) if es[h]&pair),None)
        assert (ts[f]-u if f else 0)==delay
        # first future row in window containing an endpoint, as required before a delayed transition
        visit=any(a in x[h] or c in x[h] for h in range(j+1,end-1))
        if f and f>j+1:assert visit
        k=next((h-j for h in range(j+1,min(j+9,len(ts))) if es[h]&pair),0)
        results.append((end-j-1,int(visit and f!=j+1),int(bool(f and 1<f-j<=4)),int(bool(f and f-j>4)),int(k>1) if j+8<len(ts) else np.nan))
    z=z.copy()
    z[['future','visit','early','later','eight']]=pd.DataFrame(results,index=z.index)
    assert (z.early+z.later==z.late).all()
    return z
def main():
    data={(w,i):(L,t,x) for w,i,L,t,x in inputs()}
    out=[]
    for w in works:
        d=pd.read_pickle(w+'.pkl')
        d=pd.concat([future(w,i,*data[w,i],z) for i,z in d.groupby('id')])
        for m in ('share','rows','time','edges'):
            y=pairs(d,m)
            y=y[y.both==0]
            subsets=dict(controls(y,m))
            if m=='rows':
                subsets['empty']=y[(y.steps2==1)&(y.steps1>1)]
            if m=='share':
                v=subsets['sameDLocal']
                subsets['sameFuture']=v[v.future1==v.future2]
                subsets['sameTotal']=v[v.degree1+1==v.degree2]
            for name,v in subsets.items():
                if v.empty:continue
                row=dict(world=w,mode=m,control=name,n=v.g.nunique())
                for k in ['future','visit','early','later','late','four','eight','steps','age','volume']:
                    if k in v:continue
                    z=v.dropna(subset=[k+'1',k+'2']).groupby('g')[[k+'1',k+'2']].mean()
                    row[k+'1'],row[k+'2']=z.mean()
                    row[k]=(z.iloc[:,0]-z.iloc[:,1]).mean()
                out.append(row)
    pd.DataFrame(out).to_csv('follow.csv',index=False,float_format='%.8g')
if __name__=='__main__':main()
