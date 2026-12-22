"""Conditional pairing only. Supply the unordered incident edges for this test."""
from trial import *
out=[]
for guide,rule in product(['all','A'],['XOR','G3']):
    z={}
    for s in SONGS:
        X=s['seq'];ix={a:i for i,a in enumerate(sorted(set().union(*X)))}
        h=Engine(len(ix),rule=='XOR')
        for t,j,_ in play(s):
            g,w=h.read()
            def has(v):return lambda a,b:bool(v[ix[a]]&(1<<ix[b]))
            if j:
                if j>2:
                    a,b,c=X[j-3:j]
                    for x in set(b)-{'rest'}:
                        if b.count(x)!=2:continue
                        I=[i for i,v in enumerate(b) if v==x]
                        l=[a[i] for i in I];r=[c[i] for i in I]
                        if 'rest' in l+r or x in l+r or len(set(l))<2 or len(set(r))<2:continue
                        for m in modes[2:]:
                            P=optimal(l,r,m,has(g),has(w))
                            u=z.setdefault(m,Counter())
                            u['n']+=1
                            u['tie' if len(P)>1 else 'ok' if P[0][0][1]==0 else 'wrong']+=1
                L,R=[sorted(v for v in y if v!='rest') for y in X[j-2:j]]
                obs=set(product(L,R)) if guide=='all' else common([{(L[i],R[k]) for i,k in p} for p in optimal(L,R,guide,has(g),has(w))])
                for a,b in obs:
                    if a!=b:w[ix[a]]|=1<<ix[b]
            h.h.append(w)
    for m,u in z.items():
        out.append(dict(guide=guide,rule=rule,mode=m,n=u['n'],ok=u['ok'],wrong=u['wrong'],hold=u['tie'],force_error=(u['wrong']+u['tie']/2)/u['n']))
save('forks',out)
