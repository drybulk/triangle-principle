"""Finite diagnostic. Past counts, read flags and scoring are external to the update."""
from collections import Counter
from itertools import permutations
from pathlib import Path
import csv

def step(g,f,obs,xor,k,s,mode,cut):
    # Edge state (remaining reads, D=derived, O=observed, L=long)
    w={a+b+c for a,b in g for x,c in g if x==b and a!=c and
       (((a+b in f)!=(b+c in f)) if xor else a+b in f)}
    p={q[0]+q[2] for q in w-{cut}}
    z={e:(r-1,v) for e,(r,v) in g.items() if r>1}
    for e in p|obs:
        if mode=='fixed':
            z[e]=(k,'O')
        elif e in obs:
            old=g.get(e,(0,''))[1]
            promote=(mode=='world' and old in ('D','L')) or mode=='all32'
            z[e]=(32,'L') if promote else (k,'O')
        elif e not in g:
            z[e]=(s,'D')
    return z,(p|obs)&z.keys(),w

targets=[''.join(i) for i in permutations('abcd',2)]
def run(xor,k,s,mode,gap=12,contact=1,cut=None,reorder=False):
    q=3+contact+gap
    xs={1:{'bc'},2:{'ab'},3+contact:{'ac'},q:{'da'}}
    if reorder:
        if xor:xs[1],xs[2]=set(),{'ab','bc'}
        else:xs[1],xs[2]={'ab'},{'bc'}
    g={};f=set();read=set();count=Counter()
    for t in range(1,q+2):
        o=xs.get(t,set())
        if t==3+contact:pre=g.get('ac',(0,''))[0]
        if t==q+1:at=g.get('ac',(0,''))[0]
        g,f,w=step(g,f,o,xor,k,s,mode,cut if t==3 else None)
        count.update(o)
        read=(read|{e for v in w for e in (v[:2],v[1:])})&g.keys()
        if t==3+contact:promoted=g['ac'][1]=='L'
        assert len(g)<=12 and all(1<=r<=32 for r,_ in g.values())
    assert ('dac' in w)==('dc' in g)==bool(at)
    hist={e for e in count if count[e]==max(count.values())}
    top={e for e in g if count[e]==max(count[z] for z in g)}
    sets={'G':set(g),'read':read,'online':hist,'top':top}
    rec=dict(rule='XOR' if xor else 'G3',k=k,s=s,mode=mode,gap=gap,contact=contact,
        cut=cut or '-',reorder=int(reorder),before_contact=pre,long=int(promoted),before_probe=at,
        W=' '.join(sorted(w)),born=int('dc' in g))
    for key,a in sets.items():
        rec[key]=' '.join(sorted(a))
        rec[key+'_n']=len(a)
    return rec,sets

def save(name,rows):
    with (Path(__file__).parent/(name+'.csv')).open('w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        w.writeheader();w.writerows(rows)

if __name__=='__main__':
    spans=[];lags=[];scores=[]
    for x in [0,1]:
        arms=[(k,2,'fixed',None,False) for k in (4,8)]+[(8,2,'all32',None,False)]
        arms += [(8,s,m,c,r) for s in (2,4) for m,c,r in [
            ('world',None,False),('off',None,False),('world','abc',False),('world',None,True)]]
        for k,s,m,c,r in arms:
            for gap in range(1,37):
                a,sets=run(x,k,s,m,gap,1,c,r)
                spans.append(a)
                limit=32 if m=='all32' or (m=='world' and not(c or r)) else k
                assert a['born']==int(gap<limit)
                if gap==12:
                    for y in targets:
                        z={name:(int(y in v)/len(v) if v else '') for name,v in sets.items()}
                        scores.append({**{name:a[name] for name in ('rule','k','s','mode','cut','reorder')},'target':y,**z})
            if m=='world' and not(c or r):
                for contact in range(7):
                    a,_=run(x,k,s,m,12,contact)
                    lags.append(a)
                    assert a['born']==a['long']==int(0<contact<=s)
    save('mini',spans);save('mini_time',lags);save('mini_score',scores)
    print(len(spans),len(lags),len(scores))
