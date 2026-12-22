from sample import *
from match import save,base,scene
from multiprocessing import Pool
from collections import Counter
def run(n):
    rng=Random(370000+n)
    result=[]
    for w,u in groupby(inputs(),lambda z:z[0]):
        samples=[]
        for _,i,L,t,x in u:
            y=trail(x,rng) if n else x
            assert Counter(zip(x,x[1:]))==Counter(zip(y,y[1:]))
            samples.append(sample(w,i,L,t,y))
        d=pd.concat(samples)
        d=d[d.r!=3]
        for m,k in [('exact',base+['age']),('bin',base+['bin']),('joint',base+['bin','steps']),('scene',scene+['age'])]:
            a=d.groupby(k+['r'])[['hit','late']].mean().unstack().dropna()
            for b in (0,1):
                q=a[a.index.get_level_values('both')==b]
                result.append(dict(seed=n,world=w,mode=m,both=b,n=len(q),diff=(q.hit[1]-q.hit[2]).mean(),late=(q.late[1]-q.late[2]).mean()))
    return result
if __name__=='__main__':
    with Pool(4) as p:
        out=[]
        for z in p.imap(run,range(13)):
            out+=z;save(out,'paths');print(z[0]['seed'],flush=True)
