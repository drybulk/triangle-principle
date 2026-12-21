"""Same transition on atoms, names and mixed paths. No pivot property after the fork."""
from pathlib import Path
import sys,csv
from collections import defaultdict
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parent/'030'))
from witness import SONGS,play,apply,candidates

def before():
    g,f,v={},set(),{}
    seq={t:x for t,_,x in play(SONGS[14],4)}
    for t in range(1,64):g,f,v=apply(g,v,candidates(g,f,v),seq[t])
    w=candidates(g,f,v)
    assert w['g','E']=={'G','c#'} and ('g','E') not in g
    y,h,_=apply(g,v,w,seq[64])
    for u in ['G','c#']:
        assert apply(g,v,candidates(g,f-{('g',u)},v),seq[64])[:2]==(y,h)
    assert (len(y),len(h))==(32,13)
    return y,h

def write(x,y,z,name=lambda a,b:(a,b)):
    p,q,r=name(x,y),name(y,z),name(x,z)
    return {(x,p),(y,q),(r,z)}, {(p,r),(q,r)}
def init(mode):
    g,f=before()
    i,j=write('g','G','E');k,l=write('g','c#','E')
    extra={'flat':set(),'shadow':j|l,'ports':i|k,'G':i|k|j,'c#':i|k|l,'both':i|k|j|l,
           'G-only':i|j,'c#-only':k|l}[mode]
    return g|dict.fromkeys(extra,8),f|extra

def plain(e):return all(isinstance(x,str) for x in e)
def project(s):return frozenset(e for e in s if plain(e))
def tri(g,f):
    out=defaultdict(set)
    for a,b in g:out[a].add(b)
    return {(a,b,c) for a,b in f for c in out[b] if a!=c}
def advance(g,h,k=8,freeze=False):
    y={e:(k if freeze else v-1) for e,v in g.items() if freeze or v>1}
    return y|dict.fromkeys(h,k),h
def replay(mode,freeze=False):
    g,f=init(mode)
    rows=[];seen={};miss=0
    for t in range(1025):
        key=(frozenset(g.items()),frozenset(f))
        if key in seen:
            start=seen[key];period=t-start
            body=rows[start:]
            def p(idx):
                return next(j for j in range(1,period+1) if period%j==0 and all(body[i][idx]==body[(i+j)%period][idx] for i in range(period)))
            return rows,start,period,p(0),p(1),miss
        seen[key]=t
        w=tri(g,f)
        h={(x,z) for x,y,z in w}
        miss+=len(f-{(x,y) for x,y,z in w})
        y,n=advance(g,h,freeze=freeze)
        rows.append((project(w),w,project(n),project(y),project(n-g.keys()),project({e for e in y if y[e]==8})))
        g,f=y,n
    raise RuntimeError(mode)
def row(run,i):
    rows,start,p,*_=run
    return rows[i if i<start else start+(i-start)%p]
def compare(a,b):
    from math import lcm
    return [next((65+i for i in range(max(a[1],b[1])+lcm(a[2],b[2])) if row(a,i)[j]!=row(b,i)[j]),0) for j in range(5)]
if __name__=='__main__':
    with open(here/'fork15.csv','w') as f:
        print('frozen,mode,vs,first_base_W,first_all_W,first_F,first_G,first_new,start,period,W_base,W_all,due_unused,cycle_births,cycle_g,cycle_f',file=f)
        for freeze in [False,True]:
            runs={x:replay(x,freeze) for x in ['flat','shadow','ports','G','c#','both','G-only','c#-only']}
            for x,r in runs.items():
                rows,t,p,u,v,m=r
                for z in (['flat'] if x in ['flat','ports','shadow'] else ['ports']+(['G'] if x=='c#' else [])):
                    diff=compare(r,runs[z])
                    if x=='shadow':assert not any(diff[j] for j in (0,2,3,4))
                    print(int(freeze),x,z,*diff,t,p,u,v,m,sum(len(h[4]) for h in rows[t:]),len(rows[-1][3]),len(rows[-1][2]),sep=',',file=f)
            for j in range(12):
                a,b=row(runs['G'],j),row(runs['c#'],j)
                print(freeze,j+65,'W',len(a[0]^b[0]),'F',a[2]^b[2],'G',a[3]^b[3])
