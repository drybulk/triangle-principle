from period import replay,SONGS,csv,period
from itertools import permutations

def eternal(g,f):
    seen={};ws=[]
    while (g,f) not in seen:
        seen[g,f]=len(ws)
        w={(a,b,d) for a,b in g for c,d in g if c==b and a!=d and (((a,b) in f)!=((c,d) in f))}
        ws.append(w)
        f=frozenset((a,c) for a,b,c in w)
        g=g|f
        assert len(ws)<10000
    return len(g),period(ws[seen[g,f]:])
u,S=replay(SONGS[34],2,4)
nodes=sorted(set(a for g,_,_ in S for e in g for a in e))
def perm(x,p):return {tuple(p[c] for c in e) for e in x}
def isos(a,b):
    return [p for v in permutations(nodes) if (p:=dict(zip(nodes,v))) and all(perm(x,p)==y for x,y in zip(a,b))]
out=[]
for i,(g,f,w) in enumerate(S):
    v=S[(i+4)%8]
    h,p=eternal(g,f)
    z=isos(S[i],v)
    common=[q for q in z if all(perm(S[j][2],q)==S[(j+4)%8][2] for j in range(8))]
    add=S[(i+1)%8][0]-g
    for e in sorted(add) or [None]:
        when=next((d for d in range(1,9) if any(e in [t[:2],t[1:]] for t in S[(i+d)%8][2])),None)
        out.append(dict(phase=i,added=e,firstRead=when,iso=len(z),common=len(common),offG=h,offWperiod=p))
assert common and all(r["offWperiod"]==2 for r in out)
print(nodes,common)
with open('phase.csv','w') as f:
    w=csv.DictWriter(f,fieldnames=list(out[0]),lineterminator='\n');w.writeheader();w.writerows(out)
