"""Observation-only audit. Evaluate before inserting this tick."""
from run import *
from report import *
rows=[]
for s in SONGS:
    seen=set();chunks=[];reach=set();counts=Counter()
    for t,_,o in play(s):
        recent=set().union(*chunks[-8:])
        reverse={(b,a) for a,b in recent}
        two={(a,c) for a,b in recent for x,c in recent if b==x and a!=c}-recent
        counts.update(dict(two=len(two) if o else 0,twoHits=len(two&o),twoFirst=len((two&o)-seen),twoEmpty=0 if o else len(two)))
        src={a for a,b in seen};dst={b for a,b in seen}
        possible={e for e in o if e[0] in src and e[1] in dst}
        counts.update(dict(truth=len(o),first=len(o-seen),noEndpoint=len(o-possible),disconnected=len(possible-reach),
            reachable=len(o&reach),reverseHits=len(o&reverse),reverseBeyond=len((o&reverse)-reach),reverseFirst=len((o&reverse)-seen),copy=len(o&recent)))
        chunks.append(o)
        for a,b in sorted(o):
            left={a}|{x for x,y in reach if y==a}
            right={b}|{y for x,y in reach if x==b}
            reach.update((x,y) for x in left for y in right if x!=y)
        seen.update(o)
    rows.append(dict(song=s['id'],**counts))
write('boundary',rows)
print({k:sum(r[k] for r in rows) for k in counts})
