"""Exact counts of serial schedules, including earlier departures from the reference."""
from core import *
from math import factorial

def solve():
    for w,i,k,s,_ in tracks():
        if (w,i,k)==('bach',34,4):break
    print('86',s[85],raw(s[85]))
    path=next(iter(raw(s[85])))
    total=1
    live={(start(k),-1):1};rows=[]
    for j,o in enumerate(s+[empty]*64,1):
        opts=options(o);total*=sum(opts.values())
        z=Counter()
        for (q,tag),count in live.items():
            for m,num in opts.items():
                q2,g,f,W=step(q,o,m)
                z[q2,int(path in W) if j==86 else tag]+=count*num
        live=z
        assert sum(live.values())==total
        for tag in ([-1] if j<86 else [0,1]):
            v=[(q,num) for (q,l),num in live.items() if l==tag]
            if v:rows.append(dict(t=j,read86=tag,states=len(v),schedules=sum(num for q,num in v),minF=min(len(q[0][-1]) for q,num in v),maxF=max(len(q[0][-1]) for q,num in v),fixed=int(all(step(q,empty)[0]==q for q,num in v))))
    save('pivot',rows)
    print(rows[-2:])
    for w,i,k,s,_ in tracks():
        if (w,i,k)==('bach',8,8):break
    q=start(k)
    for o in s[:287]:q=step(q,o)[0]
    for m in [empty,raw(s[287])]:
        z,g,f,W=step(q,s[287],m)
        print('row288',sorted(c for a,c in z[1] if a=='ee-'),('ee-','a-') in g)
        for t in range(1,65):
            y=step(z,empty)[0]
            if y==z:
                print('mute fixed',t-1,len(y[1]),sorted({a for a,b in y[1]}));break
            z=y
if __name__=='__main__':solve()
