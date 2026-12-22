from trial import *
sys.path.insert(0,str(Path('../040').resolve()))
from period import replay,period

def cycle(s,v):
    _,u=replay(s,v,4)
    w=[x[2] for x in u]
    return w[:period(w)]
def same(w):
    return any(target==w[j:]+w[:j] for j in range(len(w)))
s=SONGS[34];target=cycle(s,2)
assert len(target)==8
def test(seq):
    a=dict(s,seq=seq)
    b=[cycle(a,i) for i in range(len(seq[0]))]
    return int(any(map(same,b))),int(any(len(x)==8 for x in b))
def register():
    # Alter only latent assignments at unisons. No change to observed notes or pitch edges.
    joins=[(j,i,k) for j,row in enumerate(s['seq']) for i,k in permutations(range(4),2) if i<k and row[i]==row[k]]
    rows=[]
    for mask in range(1<<len(joins)):
        a=[r[:] for r in s['seq']]
        for h,(j,i,k) in reversed(list(enumerate(joins))):
            if mask>>h&1:
                for r in a[j+1:]:r[i],r[k]=r[k],r[i]
        assert list(play(dict(s,seq=a)))==list(play(s))
        ok,eight=test(a)
        rows.append(dict(mask=mask,target=ok,any8=eight))
    save('exchange',rows)
    print(joins,sum(r['target'] for r in rows))
def design(rule,mode):
    X=list(map(sorted,s['seq']));ix={a:i for i,a in enumerate(sorted(set().union(*X)))}
    h=Engine(len(ix),rule=='XOR')
    opts=[]
    for t,j,_ in play(s):
        g,w=h.read()
        def has(v):return lambda x,y:bool(v[ix[x]]&(1<<ix[y]))
        if j:
            L,R=X[j-2:j]
            P=optimal(L,R,mode,has(g),has(w))
            opts.append(P)
            for a,b in common([{(L[i],R[k]) for i,k in p if L[i]!=R[k]} for p in P]):
                w[ix[a]]|=1<<ix[b]
        h.h.append(w)
    return X,opts
def decode(X,opts,seed):
    rng=random.Random(seed)
    ids=[list(range(4))];n=4
    for p in opts:
        links=common(p) if seed<0 else rng.choice(p)
        r=[None]*4
        for i,j in links:r[j]=ids[-1][i]
        for i in range(4):
            if r[i]==None:r[i]=n;n+=1
        ids.append(r)
    # Isolated singletons and segments with no movement cannot sustain W.
    seq=[['rest']*n for _ in X]
    for r,u,x in zip(seq,ids,X):
        for i,a in zip(u,x):r[i]=a
    ok,eight=0,0
    for i in range(n):
        if len({r[i] for r in seq}-{'rest'})<3:continue
        w=cycle(dict(s,seq=seq),i)
        ok|=int(same(w));eight|=int(len(w)==8)
    return ok,eight,n
def job(args):
    rule,mode=args
    x,opts=design(rule,mode)
    size=1
    for p in opts:size*=len(p)
    o,e,n=decode(x,opts,-1)
    stats=[decode(x,opts,k) for k in range(64)]
    return dict(guide=rule,mode=mode,choices=size,segments=n,hold=o,hold8=e,forced=sum(z[0] for z in stats),forced8=sum(z[1] for z in stats))
if __name__=='__main__':
    register()
    with Pool(6) as p:save('tracks',p.map(job,product(['G3','XOR'],modes[2:])))
