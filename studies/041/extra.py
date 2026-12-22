from trial import *
from itertools import groupby
from collections import defaultdict
def more():
    with open('../037/extra.csv') as f:
        for name,rows in groupby(csv.DictReader(f),lambda r:r['work']):
            d=defaultdict(set)
            for r in rows:d[int(r['t'])].add(int(r['pitch']))
            yield name,sorted(d),[sorted(d[t]) for t in sorted(d)]
def test(args):
    name,t,x,mode=args
    ix={a:i for i,a in enumerate(sorted(set().union(*x)))}
    h=Engine(len(ix),True)
    c=Counter()
    for j,(L,R) in enumerate(zip(x,x[1:])):
        g,w=h.read()
        def has(v):return lambda a,b:bool(v[ix[a]]&(1<<ix[b]))
        mask=0
        for a in L:mask|=g[ix[a]]
        hit=sum(bool(mask&(1<<ix[b])) for b in R)
        for k in ['total']+(['after'] if j and max(len(x[j-1]),len(L))>1 else []):
            c[k]+=1;c[k+'N']+=mask.bit_count();c[k+'H']+=hit;c[k+'Y']+=len(R)
        if mode=='all' or len(L)==len(R)==1:obs=set(product(L,R))
        else:
            P=optimal(L,R,mode,has(g),has(w))
            obs=common([{(L[i],R[k]) for i,k in p} for p in P])
        for a,b in obs:
            if a!=b:w[ix[a]]|=1<<ix[b];c['writes']+=1
        h.h.append(w)
    return dict(world=name,mode=mode,**c)
if __name__=='__main__':
    _,t,x=next(worlds('piano'))
    with Pool(6) as p:save('extra',p.map(test,[(n,t,x,m) for n,t,x in [('BWV848',t,x),*more()] for m in ['all','A','EGW','M']],chunksize=1))
