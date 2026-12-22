"""Resolve two successive assignments without voice labels. Reveal the score only for scoring."""
from trial import *
def job(args):
    rule,m=args
    c=Counter()
    for s in SONGS:
        X=[sorted(a for a in row if a!='rest') for row in s['seq']]
        ix={a:i for i,a in enumerate(sorted(set().union(*X)))}
        h=Engine(len(ix),rule=='XOR')
        for t,j,_ in play(s):
            g,w=h.read()
            def has(v):return lambda a,b:bool(v[ix[a]]&(1<<ix[b]))
            if j:
                L,R=X[j-2:j]
                P=optimal(L,R,m,has(g),has(w))
                if j>2:
                    for x in set(L):
                        if L.count(x)!=2:continue
                        B=[i for i,a in enumerate(L) if a==x]
                        # Marginalise the two occurrence permutations at the collision.
                        U={tuple(sorted(X[j-3][i] for i,k in p if k in B)) for p in prev}
                        V={tuple(sorted(R[k] for i,k in p if i in B)) for p in P}
                        decision=None
                        if len(U)==len(V)==1:
                            u,v=next(iter(U)),next(iter(V))
                            if len(u)==len(v)==2 and len(set(u))==len(set(v))==2 and x not in u+v:
                                opt=optimal(u,v,m,has(g),has(w))
                                if len(opt)==1:decision={(u[i],v[k]) for i,k in opt[0]}
                        a,b,d=s['seq'][j-3:j]
                        y=[(l,r) for l,k,r in zip(a,b,d) if k==x]
                        if any(x in z or 'rest' in z for z in y) or any(len(set(z))!=2 for z in zip(*y)):continue
                        c['n']+=1
                        c['hold' if decision is None else 'ok' if decision==set(y) else 'wrong']+=1
                prev=P
                for a,b in common([{(L[i],R[k]) for i,k in p} for p in P]):
                    if a!=b:w[ix[a]]|=1<<ix[b]
            h.h.append(w)
    assert c['n']==66
    return dict(rule=rule,mode=m,n=c['n'],ok=c['ok'],wrong=c['wrong'],hold=c['hold'])
if __name__=='__main__':
    with Pool(4) as p:save('blind',p.map(job,product(['XOR','G3'],['EGW','A','AGW','EGWA'])))
