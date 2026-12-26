"""Independent literal set replay and subsequent readouts for the immediate write exchange."""
from loss import *
def replay(case):
    case,kind=case
    sid,j,b,i,k=case
    s=SONGS[sid-1];X=s['seq'];seq=list(play(s));t0=next(t for t,l,o in seq if l==j+1)
    # One-time swap only. Each independent channel uses the 40th study's XOR.
    h=[[deque([set()]*8,maxlen=8) for _ in range(4)] for _ in range(2)]
    rows=[];past=Counter();L=set();ordinal=0;diff=False
    for t,l,o in seq[:t0+32]+[(t,0,set()) for t in range(len(seq)+1,t0+33)]:
        O=[set() for _ in range(4)]
        if l:
            for v,(a,c) in enumerate(zip(*X[l-2:l])):
                if a!=c and 'rest' not in (a,c):O[v].add((a,c))
        assert set.union(*O)==o
        G=[];W=[]
        for u,H in enumerate(h):
            g0=set();w0=set()
            for v,q in enumerate(H):
                g=set.union(*q);f=q[-1];adj=defaultdict(set)
                for a,c in g:adj[a].add(c)
                w={(a,z,c) for a,z in g for c in adj[z] if a!=c and (((a,z) in f)!=((z,c) in f))}
                g0|=g;w0|=w
                r=({i:k,k:i}.get(v,v) if (t==t0 or (kind==1 and t>t0)) and u else v)
                q.append({(a,c) for a,z,c in w}|O[r])
            G.append(g0);W.append(w0)
        if t>t0:
            if o:ordinal+=1
            P=[{e for e in g if e[0] in L} for g in G]
            def pick(z):
                z=z or {e for e in past if e[0] in L}
                best=max((past[e] for e in z),default=0)
                A={e for e in z if past[e]==best}
                return len(A&o)/max(len(A),1)
            a,c=P
            budget=min(len(a),len(c))
            def equal(z):return len(z&o)*budget/max(len(z),1)
            def single(z):return len(z&o)/max(len(z),1)
            rows.append(dict(kind=kind,distinct=int(len({X[z][v] for z in (j-2,j) for v in (i,k)})==4),budget=budget,origN=len(a),swapN=len(c),eo=equal(a),es=equal(c),uo=single(a),us=single(c),base=pick(set()),song=sid,row=j+1,pivot=b,dt=t-t0,obs=ordinal if o else 0,
                W=int(W[0]!=W[1]),G=int(G[0]!=G[1]),pred=int(P[0]!=P[1]),hits=int(P[0]&o!=P[1]&o),
                plus=len((P[0]-P[1])&o),minus=len((P[1]-P[0])&o),original=pick(P[0]),exchanged=pick(P[1])))
        if l:L=set(X[l-1])-{'rest'}
        past.update(o)
    return rows
if __name__=='__main__':
    import pandas as pd
    with Pool(6) as p:r=p.map(replay,product(cases(),[1,2]))
    save('audit',sum(r,[]))
    df=pd.read_csv('audit.csv')
    for kind,d in df.groupby('kind'):
        c=pd.read_csv('swap.csv').query("rule=='XOR' & ttl==8 & clock=='score' & arm=='split' & kind==@kind")
        for t,name in [(1,'now'),(9,'late')]:assert list(d[d.dt==t].W)==list(c[name])
        assert list(d[d.obs==1].hits)==list(c[c.valid==1].hit)
        print('kind',kind,'W32',sum(d[d.dt==32].W))
        for z in [d[d.obs>0],d[(d.obs>0)&(d.distinct==1)]]:
            print(len(z),z[['hits','plus','minus','origN','swapN','eo','es','original','exchanged','base']].sum().round(4).to_dict())
            u=z[z.budget>0];print(len(u),u.uo.sum(),u.us.sum())
            a=z.groupby('song')[['original','exchanged','plus','minus']].sum()
            for q in [a.original-a.exchanged,a.plus-a.minus]:print((q>1e-8).sum(),(q< -1e-8).sum())
