"""Set-based replay of every shortlisted run, independent of bit-parallel scan."""
from analyze import *
from run import trials
M='*'
def tick(g,o,mode,skip=None):
    out=defaultdict(list)
    for (a,b),r in g.items():out[a].append((b,r==8))
    w={(a,b,c) for (a,b),r in g.items() for c,f in out[b] if a!=c and (r==8)!=f}
    used={e[:2] for e in w}|{e[1:] for e in w}
    p={(a,c) for a,b,c in w}
    h=[p|o,(p-used)|o,(p|o)-used][mode]
    if skip:h.discard(skip)
    return {e:v-1 for e,v in g.items() if v>1}|dict.fromkeys(h,8),w
def cut(g,c):return {e:v for e,v in g.items() if e!=(M,c)}
def counts(g):return len(g),sum(v==8 for v in g.values())
def outgoing(g):return {b:v for (a,b),v in g.items() if a==M}
def check(rows,seq,mode):
    hist=[{}];W=[set()];result=[]
    for t in range(1,max(int(r['t2']) for r in rows)+2):
        g,w=tick(hist[-1],seq.get(t,set()),mode);hist.append(g);W.append(w)
    outs=list(map(outgoing,hist))
    for r in rows:
        a,d,j,t=[int(r[k]) for k in ('t1','loss','birth','t2')]
        c,z,b=r['c1'],r['c2'],r['b']
        assert 8 not in outs[j-1].values() and outs[j-1] and all(z not in g for g in outs[:j])
        assert (M,b,z) in W[j] and outs[j][z]==8
        assert all(z in g for g in outs[j:t])
        assert a<=d<j and c not in outs[d]
        lastless=all(c not in g for g in outs[d:t])
        for tag,u,v in [('1',a,c),('2',t,z)]:
            x,l=r['x'+tag],r['u'+tag]
            h,_=tick(cut(hist[u-1],v),seq[u],mode)
            _,w=tick(h,seq.get(u+1,set()),mode)
            assert (x,M,v) in W[u] and hist[u][x,v]==8 and h.get((x,v))!=8
            assert (x,v,l) in W[u+1]-w and counts(hist[u])!=counts(h)
            assert int(r['new'+tag])==int((x,v) not in hist[u-1])
            r['size'+tag]='/'.join(map(str,counts(hist[u])+counts(h)))
        # Suppress only that first write, leaving all other simultaneous updates unchanged.
        g=cut(hist[j],z)
        for u in range(j+1,t+1):g,w=tick(g,seq[u],mode)
        _,after=tick(g,seq.get(t+1,set()),mode)
        r['absent']=int(lastless)
        r['birthNeeded']=int((r['x2'],z,r['u2']) not in after and g.get((r['x2'],z))!=8)
        r['gap']=next(j-i-1 for i in range(j-1,0,-1) if 8 in outs[i].values())
        r['prior']=str(sorted(outs[j-1].items()))
        r['oldBefore']=int(c not in outs[j-1])
        r['returnGone']=int(c not in outs[t])
        result.append(r)
    return result
if __name__=='__main__':
    groups=defaultdict(list)
    for r in read('pairs'):
        if r['before']=='1':groups[key(r)].append(r)
    passed=[]
    for i,x,start,seq,_ in trials():
        seq=seq|{start:seq[start]|{(x,M),(M,x)}}
        for mode in range(3):
            rows=groups[str(i),x,str(mode)]
            if rows:passed+=check(rows,seq,mode)
    with open('verified.csv','w') as f:
        w=csv.DictWriter(f,list(passed[0]),lineterminator='\n');w.writeheader();w.writerows(passed)
    for m in '012':
        p=[r for r in passed if r['mode']==m]
        for test in ['absent','birthNeeded','returnGone']:
            p=[r for r in p if r[test]]
            print(m,test,len(p),len(set(map(key,p))),len(set(r['song'] for r in p)))
