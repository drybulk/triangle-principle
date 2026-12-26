from pathlib import Path
import csv,sys
from itertools import product
from collections import Counter,defaultdict,deque
from multiprocessing import Pool
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play

def cases():
    for s in SONGS:
        for j,(l,m,r) in enumerate(zip(s['seq'],s['seq'][1:],s['seq'][2:]),2):
            for b in sorted(set(m)-{'rest'}):
                if m.count(b)!=2:continue
                i,k=[v for v,x in enumerate(m) if x==b]
                u,d=l[i],l[k];c,e=r[i],r[k]
                if 'rest' in (u,d,c,e) or b in (u,d,c,e) or u==d or c==e:continue
                yield s['id'],j,b,i,k
def bits(v):
    while v:
        q=v&-v;yield q.bit_length()-1;v-=q

# Internal vertex codes reduce modulo n to observed symbols.
class State:
    def __init__(self,n,N,k,xor):
        self.n=n;self.N=N;self.xor=xor;self.h=deque([[0]*N]*k,maxlen=k)
    def clone(self):
        z=State(self.n,self.N,len(self.h),self.xor);z.h=self.h.copy();return z
    def read(self,collect=False,cut=None):
        n=self.n;g=list(self.h[0]);f=self.h[-1]
        for q in list(self.h)[1:]:
            for i,v in enumerate(q):
                if v:g[i]|=v
        out=[0]*self.N;w={}
        for a,v in enumerate(g if self.xor else f):
            if not v:continue
            z=0
            for b in bits(v):
                r=(g[b]^f[b] if f[a]>>b&1 else f[b]) if self.xor else g[b]
                r&=~(1<<a)
                if cut:r&=~cut.get((a,b),0)
                if collect and r:
                    key=(a%n,b%n)
                    x=r
                    if x>>n:
                        x=0
                        for h in range(0,self.N,n):x|=(r>>h)&((1<<n)-1)
                    x&=~(1<<(a%n))
                    if x:w[key]=w.get(key,0)|x
                z|=r
            out[a]=z
        return g,out,w
    def put(self,p,obs):
        u=p[:]
        for a,b in obs:u[a]|=1<<b
        self.h.append(u)
    def proj(self,g):
        n=self.n
        return {(i%n,j%n) for i,r in enumerate(g) for j in bits(r) if i%n!=j%n}

def one(arg):
    (sid,j,b,i,k),rule,ttl,clock=arg
    s=SONGS[sid-1];rows=s['seq']
    sy=sorted(set().union(*rows)-{'rest'});n=len(sy);ix=dict(zip(sy,range(n)))
    q=ix[b];B=rows[j-1]
    keys=dict(song=sid,row=j+1,pivot=b,rule=rule,ttl=ttl,clock=clock)
    trace=list(play(s,rate=4 if clock=='score' else 0))
    t0=next(t for t,l,o in trace if l==j+1)
    stop=next((t for t,l,o in trace if t>t0 and o),None)
    valid=int(stop is not None)
    if not valid:stop=t0+1
    truth=set()
    keys.update(valid=valid,distinct=int(len({rows[h][v] for h in (j-2,j) for v in (i,k)})==4))
    keys.update(gap=t0-max(t for t,l,o in trace if t<t0 and l),until=stop-t0)
    last=set();freq=Counter()
    for t,l,o in trace:
        if t<=t0:
            freq.update((ix[a],ix[c]) for a,c in o)
            if l:last={ix[x] for x in rows[l-1] if x!='rest'}
        if t==stop:truth={(ix[a],ix[c]) for a,c in o}

    online={e for e in freq if e[0] in last}
    def score(es,rank=False):
        if not es:return 0.
        if rank:
            m=max(freq[e] for e in es);es={e for e in es if freq[e]==m}
        return len(es&truth)/len(es)
    base=score(online,True)
    out=[];runs={}
    horizon=next((t for t,l,o in trace if t>t0+1 and o),None)
    Dstop=horizon or t0+2
    Dtruth={(ix[a],ix[c]) for a,c in trace[Dstop-1][2]} if horizon else set()
    Dfreq=freq.copy()
    Dlast=last
    for t,l,o in trace[t0:Dstop-1]:
        Dfreq.update((ix[a],ix[c]) for a,c in o)
        if l:Dlast={ix[a] for a in rows[l-1] if a!='rest'}
    def Dscore(es):
        if not es:es={e for e in Dfreq if e[0] in Dlast}
        if not es:return 0.
        m=max(Dfreq[e] for e in es);best={e for e in es if Dfreq[e]==m}
        return len(best&Dtruth)/len(best)
    for arm in ['flat','split','pivot']:
        def code(a,v):
            x=ix[a];return x+n*v if arm=='split' or (arm=='pivot' and x==q) else x
        N=n if arm=='flat' else n*4
        for swap in ([0] if arm=='flat' else [0,1,2]):
            def channel(v):return (k if v==i else i if v==k else v) if swap else v
            inp=[]
            for t,l,o in trace[:t0+max(9,Dstop-t0)]:
                es=set()
                if l:
                    for v,(a,c) in enumerate(zip(*rows[l-2:l])):
                        u=channel(v) if l==j+1 or (l>j+1 and swap==1) else v
                        if a!=c and 'rest' not in (a,c):es.add((code(a,u),code(c,u)))
                assert {(a%n,c%n) for a,c in es}=={(ix[a],ix[c]) for a,c in o}
                inp.append(es)
            inp.extend([set()]*10)
            h=State(n,N,ttl,rule=='XOR')
            for o in inp[:t0]:h.put(h.read()[1],o)
            g,p,w=h.read(True)
            paths=[]
            for v,u in product((i,k),repeat=2):
                a=code(rows[j-2][v],v);m=code(b,v);z=code(rows[j][u],channel(u))
                if m!=code(b,channel(u)) or a==z:continue
                if w.get((a%n,q),0)>>(z%n)&1 and (g[a]>>m&1) and (g[m]>>z&1):
                    x=h.h[-1][a]>>m&1;y=h.h[-1][m]>>z&1
                    if (x!=y if rule=='XOR' else x):
                        alt=any(r!=m and (g[r]>>z&1) for r in bits(g[a]))
                        paths.append((a,m,z,v==u,alt))
            def follow(cut):
                z=h.clone();W=[];pred=set();F=set();G=[];writes=None
                for d in range(1,max(9,Dstop-t0)+1):
                    a,r,v=z.read(True,cut if d==1 else None)
                    if d<=9:W.append(v);G.append(z.proj(a))
                    if t0+d==Dstop:dp={e for e in z.proj(a) if e[0] in Dlast}
                    if t0+d==stop:
                        pred={e for e in z.proj(a) if e[0] in last}
                        F={e for e in z.proj(z.h[-1]) if e[0] in last}
                    z.put(r,inp[t0+d-1])
                    if d==1:writes=tuple(z.h[-1])
                return W,G,pred,F,writes,dp
            full=follow({})
            runs[arm,swap]=full
            for kind in ((['all','same','cross','noAlt','alt'] if arm=='flat' else ['all'])+(['single'+str(ii) for ii in range(len(paths))] if not swap else [])):
                sel=[paths[int(kind[6:])]] if kind.startswith("single") else [r for r in paths if dict(all=True,same=r[3],cross=not r[3],noAlt=not r[4],alt=r[4])[kind]]
                mask=defaultdict(int)
                for a,m,c,_,_ in sel:mask[a,m]|=1<<c
                cut=follow(mask) if mask else full
                W,G,C,F,D,A=full;V,H,E,J,U,Z=cut
                diff=[t for t in range(1,9) if W[t]!=V[t]]
                out.append(dict(**keys,arm=arm,swap=swap,cut=kind,paths=len(sel),inputs=len(paths),delayed=int(bool(horizon)),Dchange=int(A!=Z),Dhit=int(A&Dtruth!=Z&Dtruth),
                    Dscore=Dscore(A),Dcut=Dscore(Z),Dbase=Dscore(set()),gain=len(C&truth)-len(E&truth),
                    matched=int(bool(C) and bool(E)),Cdiff=score(C)-score(E),new=sum(not (g[a]>>z&1) for a,m,z,*_ in sel),
                    lost=sum((x^y).bit_count() for x,y in zip(D,U)),future=int(bool(diff)),steps=len(diff),late=int(8 in diff),
                    diffG=int(G[1:]!=H[1:]),size=len(C),hit=len(C&truth),eligible=int(bool(C)),uniform=score(C) if C else base,ranked=score(C,True) if C else base,
                    baseline=base,baseN=len(online),change=int(C!=E),hitChange=int(C&truth!=E&truth),cutScore=score(E,True) if E else base,
                    fsize=len(F),fhit=len(F&truth),fchange=int(F!=J),fscore=score(F,True) if F else base))
    pairs=[]
    for arm,kind in product(['split','pivot'],[1,2]):
        (W,G,C,F,_,_),(V,H,E,J,_,_)=[runs[arm,z] for z in [0,kind]]
        pairs.append(dict(**keys,arm=arm,kind=kind,now=int(W[0]!=V[0]),future=int(W[1:]!=V[1:]),late=int(W[8]!=V[8]),
            store=int(G!=H),pred=int(C!=E),hit=int(C&truth!=E&truth),active=int(F!=J)))
    return out,pairs
def save(name,rows):
    with open(name+'.csv','w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
if __name__=='__main__':
    tasks=list(product(cases(),['XOR','G3'],[4,8],['score','row']))
    assert len(tasks)==528
    with Pool(7) as p:r=p.map(one,tasks,chunksize=3)
    save('loss',[v for a,b in r for v in a]);save('swap',[v for a,b in r for v in b])
