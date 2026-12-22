from extra import *
def pair(q):
    name,t,x=q
    ix={a:i for i,a in enumerate(sorted(set().union(*x)))}
    e=[Engine(len(ix),True) for _ in range(2)]
    c=Counter(dict.fromkeys('obsDiff gDiff predDiff hitDiff plus minus addHit lostHit'.split(),0))
    for L,R in zip(x,x[1:]):
        masks=[];obs=[];gs=[]
        for h,m in zip(e,['M','EGW']):
            g,w=h.read()
            gs.append(g)
            def has(v):return lambda a,b:bool(v[ix[a]]&(1<<ix[b]))
            mask=0
            for a in L:mask|=g[ix[a]]
            masks.append(mask)
            P=optimal(L,R,m,has(g),has(w)) if max(len(L),len(R))>1 else [[(0,0)]]
            z=common([{(L[i],R[k]) for i,k in p if L[i]!=R[k]} for p in P])
            obs.append(z)
            for a,b in z:w[ix[a]]|=1<<ix[b]
            h.h.append(w)
        y=sum(1<<ix[b] for b in R)
        a,b=masks
        c['obsDiff']+=obs[0]!=obs[1];c['gDiff']+=gs[0]!=gs[1]
        c['predDiff']+=a!=b;c['hitDiff']+=(a&y)!=(b&y)
        for k,v in [('plus',b&~a),('minus',a&~b),('addHit',y&b&~a),('lostHit',y&a&~b)]:c[k]+=v.bit_count()
    return dict(world=name,**c)
if __name__=='__main__':
    _,t,x=next(worlds('piano'))
    with Pool(3) as p:save('paired',p.map(pair,[('BWV848',t,x),*more()]))
