"""Independent replay. Probe only the two true bundles' symmetric difference."""
from pairs import *
from collections import defaultdict,Counter
from functools import reduce
from operator import or_
N=len(names)
def bits(row):
    while row:
        b=row&-row
        yield b.bit_length()-1
        row-=b
def pack(o):
    z=[0]*N
    for a,b in o:z[a]|=1<<b
    return z
def paths(g,f,e):
    a,c=e
    return [b for b in bits(g[a]) if (g[b]>>c)&1 and ((f[a]>>b)^(f[b]>>c))&1]
def write(g,f,o):
    h=o[:]
    for a,r in enumerate(g):
        for b in bits(r):h[a]|=g[b]^f[b] if f[a]>>b&1 else f[b]
        h[a]&=~(1<<a)
    return h
def replay(s,targets):
    seq=[{(names.index(a),names.index(b)) for a,b in o} for t,_,o in play(s)]
    hist=[[0]*N for _ in range(8)]
    states={};g=f=[0]*N
    for j,o in enumerate(seq*3):
        p,t=divmod(j+1,len(seq))
        if (p+1,t+1) in targets:
            older=list(map(lambda a:reduce(or_,a),zip(*hist[:-1])))
            states[p+1,t+1]=(g,f,seq[t-2],older,seq[t])
        f=write(g,f,pack(o))
        hist=hist[1:]+[f];g=list(map(lambda a:reduce(or_,a),zip(*hist)))
        if (p+1,t+1) in states:states[p+1,t+1]+= (g,)
    return states
def probe(r,st):
    p,t,u,D=map(int,[r['pass'],r['t'],r['u'],r['P']])
    a,b=st[p,t],st[p,u]
    assert a[-1]==b[-1]
    labels=a[4]^b[4]
    sign=1 if D>0 else -1
    def val(x,y,g,f):return sum((1 if e in x[4] else -1)*bool(paths(g,f,e)) for e in labels)
    assert val(a,b,*a[:2])+val(b,a,*b[:2])==D
    def trial(x,y,time):
        g,f,o,older,truth,_=x
        base=val(x,y,g,f)
        for e in sorted(labels):
            if (1 if e in truth else -1)!=sign:continue
            bs=paths(g,f,e)
            if not bs or paths(*y[:2],e):continue
            for j in bs:
                i,k=e
                left=(i,j);right=(j,k)
                active=left if f[i]>>j&1 else right
                def edit(edge,kind):
                    a,b=edge;h=g[:];z=f[:];z[a]&=~(1<<b)
                    if kind=='delete' or not older[a]>>b&1:h[a]&=~(1<<b)
                    return D+val(x,y,h,z)-base
                l,r0=[edit(edge,'delete') for edge in (left,right)]
                pre=edit(active,'prior') if active not in o else ''
                yield [r['song'],p,t,u,D,time,*[names[q] for q in (i,j,k)],len(bs),D-sign if len(bs)==1 else D,l,r0,pre,int(bool(older[active[0]]>>active[1]&1)),int(active==left),r['Copy'],r['Rev']]
    yield from trial(a,b,t);yield from trial(b,a,u)
if __name__=='__main__':
    groups=defaultdict(list)
    for r in csv.DictReader(open('selected.csv')):
        assert r['mode']=='2'
        groups[int(r['song'])].append(r)
    with open('cuts.csv','w') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow('song pass t u D at a b c routes dropW left right prior priorKeepsG firstActive Copy Rev'.split())
        for i,rows in groups.items():
            ts={(int(r['pass']),int(r[z])) for r in rows for z in ('t','u')}
            st=replay(SONGS[i-1],ts)
            for r in rows:
                cases=list(probe(r,st));assert cases
                w.writerows(cases)
