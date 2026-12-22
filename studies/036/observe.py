from worlds import *
from bisect import bisect_right
from itertools import combinations
import csv
def classify(e,f):
    a,b=e;c,d=f
    if a==c and b!=d:return 'out',a,b,d
    if b==d and a!=c:return 'in',b,a,c
    if b==c and a!=d:return 'chain',b,a,d
    if a==d and b!=c:return 'back',a,b,c
def observe(seq,end,L):
    by=defaultdict(list)
    for t,o in seq:
        for e in o:by[e].append(t)
    prev={};old={}
    for i,(t,o) in enumerate(seq):
        if t+L>end:break
        old={e:u for e,u in old.items() if t-u<=L and e not in o}
        now=sorted(o)
        pairs=((e,f,u) for f in now for e,u in old.items())
        from itertools import chain
        for e,f,u in chain(pairs,((e,f,t) for e,f in combinations(now,2))):
            item=classify(e,f)
            if not item:continue
            typ,b,a,c=item
            flip=typ=='back' or (typ!='chain' and c<a)
            if flip:a,c=c,a
            if typ=='back':typ='chain'
            order=0 if u==t else 2 if flip else 1
            ac=(a,c);ca=(c,a)
            if ac in o or ca in o or ac in old or ca in old:continue
            def arrival(edge):
                v=by.get(edge)
                if v:
                    k=bisect_right(v,t)
                    if k<len(v):return v[k]
                return end+L+1
            x=arrival(ac);y=arrival(ca)
            z=min(x,y)
            hit=z<=t+L
            direction=('both' if x==y else 'ac' if x<y else 'ca') if hit else 'none'
            newer=int((direction=='ca')==(order==1)) if hit and x!=y and order else -1
            first=int(ac not in prev and ca not in prev)
            rev=any(r in old or r in o for r in (e[::-1],f[::-1]))
            immediate=int(hit and z==seq[i+1][0])
            yield (t,typ,a,b,c,order,t-u,direction,z-t if hit else 0,newer,first,int(not rev),immediate)
        for e in now:old[e]=prev[e]=t
fields='t type a b c order lag direction delay newer first clean immediate'.split()
def save():
    with open('events.csv','w') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(['world','id','L']+fields)
        for name,L in LENGTH.items():
            if name=='text' and not (H/'text36.txt').exists():continue
            for i,ts,x in worlds(name):
                seq=render(name,ts,x)
                if name=='bach':assert seq==[(t,o) for t,_,o in play(SONGS[i-1]) if o]
                if name=='piano':assert dict(seq)=={t:o for t,o in piano.seq.items() if o}
                for l in [L//2,L,2*L]:
                    w.writerows((name,i,l,*r) for r in observe(seq,ts[-1],l))
if __name__=='__main__':save()
