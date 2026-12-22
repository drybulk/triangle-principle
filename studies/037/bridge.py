"""Reconstruct study 36, piano chain 12. Partition its original controls."""
from sample import *
from match import save
sys.path.insert(0,str(D.parent/'036'))
from last import run

def main():
    w='piano';L=384
    _,ts,x=next(worlds(w))
    e=edges(w,x)
    ts=[-10**9]+ts
    z=[];summary=[]
    for g,k in enumerate(run(w,L)):
        if k['type']!='chain' or k['order']!=1:continue
        a,b,c=[k[l] for l in 'abc']
        for j,t in enumerate(ts):
            if (b,c) not in e[j] or (a,b) in e[j] or t+L>ts[-1]:continue
            h=j
            while ts[h-1]>=t-L:h-=1
            u=set().union(*e[h:j+1])
            if (a,c) in u or (c,a) in u:continue
            r=1 if (a,b) in u else 2 if (b,a) in u else 3 if any(a in pair for pair in u) or any(a in row for row in x[h:j+1]) else 4
            hit=0
            for l in range(j+1,len(ts)):
                if ts[l]>t+L:break
                if (a,c) in e[l] or (c,a) in e[l]:hit=1;break
            z.append(dict(g=g,r=r,hit=hit))
    d=pd.DataFrame(z);d['case']=d.r==1
    for case,v in d.groupby('case'):
        assert v.g.nunique()==406
        v=v.copy();v['wt']=1/v.groupby('g').hit.transform('size')
        for r,y in v.groupby('r'):
            summary.append(dict(r=r,n=len(y),mass=y.wt.sum()/406,hit=(y.hit*y.wt).sum()/y.wt.sum()))
        assert abs((v.hit*v.wt).sum()/406-(.21305419 if case else .092044477))<1e-7
    for r in (2,3,4):
        x=d[d.r.isin([1,r])].groupby(['g','r']).hit.mean().unstack().dropna()
        summary.append(dict(r=r,n=len(x),paired1=x[1].mean(),pairedControl=x[r].mean()))
    save(summary,'bridge')
if __name__=='__main__':main()
