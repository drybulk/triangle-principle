"""At t-3 remove food once. Keep the three actual commands in both worlds."""
from probe import *
from collections import defaultdict
view=ct.CDLL('./tmp/view.so').view
U=ct.c_uint64
view.argtypes=[ct.c_void_p,ct.c_char_p,ct.c_int,U,ct.POINTER(U)]
view.restype=None
def inspect(e,mask):
    r=(U*17)()
    view(e.graph,e.arm,e.mode,mask,r)
    return tuple(r[:8]),tuple(r[8:16])
def read(p):
    with open(p) as f:return list(csv.DictReader(f))
def run(seed):
    idx={(r['arm'],int(r['t'])):r for r in read('../060/causal_probe.csv') if int(r['seed'])==seed and r['remove']=='0'}
    targets=set(idx)
    taps={}
    for a in set(a for a,t in idx):
        want={i for b,t in idx if a==b for i in range(t-3,t+1)}
        with open(f'raw/{a}-{seed}.csv') as f:
            taps[a]={int(r['t']):r for r in csv.DictReader(f) if int(r['t']) in want}
    out=[]
    for fn in sorted(Path('raw').glob(f'pre-{seed}-*.pkl')):
        t=int(fn.stem.split('-')[2])
        with fn.open('rb') as f:snap,states=pickle.load(f)
        by=defaultdict(list)
        for a in states:by[tuple(int(taps[a][i]['action']) for i in range(t-3,t))].append(a)
        for moves,arms in by.items():
            tracks={}
            for removal in (0,1):
                w=World.from_snapshot(snap)
                try:
                    b=w.beings['guest']
                    if removal:food._empty(w,b,False)
                    minds={a:getattr(mind60,a)() for a in arms}
                    for a,m in minds.items():m.restore(states[a])
                    for j in range(4):
                        i=t-3+j
                        obs=sense(w,b)
                        for a,m in minds.items():
                            q=taps[a][i];e=m.engine;prior=e.graph.raw
                            if not removal and j==3:
                                r=idx[a,t]
                                with open(f"raw/{r['group']}-{seed}-{t}.pkl",'rb') as f:_,dest=pickle.load(f)
                                assert m.state()==dest[a]
                                assert int(sum(obs['objects_mask']))==int(r['objects'])
                            mask,tie,z=e.decision(obs,m.number(obs))
                            e.graph.raw=prior
                            bits,paths=inspect(e,mask)
                            graph_step(e.graph,e.arm,mask,tie,e.mode,int(q['action']))
                            if not removal:assert (mask,tie,*z[:4])==tuple(int(q[k]) for k in ('mask','tie','action','pos','neg','ties'))
                            tracks[a,j,removal]=(mask,z[:3],bits,paths,e.graph.raw)
                        if j<3:w.step({'guest':MOVES[moves[j]-1].copy()})
                        else:
                            meal=sum(x['event']=='eat' for x in w.step({'guest':MOVES[3].copy()}))
                            assert meal==1-removal
                finally:w.close()
            for a in arms:
                targets.remove((a,t))
                for j in range(4):
                    x,z,g,p,h=tracks[a,j,0];y,v,d,r,b=tracks[a,j,1]
                    support=lambda s:sum(1<<k for k,f in enumerate(s) if f)
                    out.append(dict(seed=seed,t=t,group=idx[a,t]['group'],arm=a,j=j-3,move=moves[j] if j<3 else 0,
                        present=x,removed=y,delta=x!=y,sign=(x&96)!=(y&96),other=bool((x^y)&((1<<31)-1)),graph=h!=b,
                        state=g!=d,path=p!=r,paths=support(p),altPaths=support(r),votes=z[1:]!=v[1:],choice=z[0]!=v[0],act=z[0],alt=v[0]))
    assert not targets
    save(f'tmp/approach{seed}.csv',out)
if __name__=='__main__':run(int(sys.argv[1]))
