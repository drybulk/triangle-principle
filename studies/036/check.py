"""Directly scan real windows and validate direction, timing and path controls."""
from observe import *
from tables import load,save,pd
def check():
    d=load()
    rows=[]
    for w,L in LENGTH.items():
        changes=[]
        for i,ts,x in worlds(w):
            assert len(ts)+1==len(x)
            s=render(w,ts,x)
            p=trail(x,Random(360000))
            assert Counter(zip(p,p[1:]))==Counter(zip(x,x[1:]))
            changes.extend(a!=b for a,b in zip(x,p))
            idx={t:j for j,t in enumerate(ts)}
            times=[t for t,o in s]
            counts=Counter()
            for t,k,a,b,c,r,g,h,l,u,first,clean,im in observe(s,ts[-1],L):
                counts[k,r,h]+=1
                e,f={'chain':((a,b),(b,c)),'out':((b,a),(b,c)),'in':((a,b),(c,b))}[k]
                j=idx[t]
                recent={edge:v for v,o in s[bisect_right(times,t-L-1):bisect_right(times,t)] for edge in o}
                assert len({a,b,c})==3 and max(recent[e],recent[f])==t
                assert abs(recent[e]-recent[f])==g
                assert r==(0 if not g else 1 if recent[e]<recent[f] else 2)
                assert clean==int(not {e[::-1],f[::-1]}.intersection(recent))
                assert not {(a,c),(c,a)}.intersection(recent)
                v,y=next(((v,o) for v,o in s[bisect_right(times,t):bisect_right(times,t+L)] if {(a,c),(c,a)}&o),(t,set()))
                assert h=={(True,True):'both',(False,False):'none',(True,False):'ac',(False,True):'ca'}[(a,c) in y,(c,a) in y] and v-t==l
                if r and u>=0:
                    near,far=(c,a) if r==1 else (a,c)
                    assert u==int((near,far) in y)
                    present=set(x[j+1])
                    immediate=v==ts[j+1]
                    if immediate:assert (near if u else far) in present
                    rows.append((w,k,'nextRow' if immediate else 'later','both' if near in present and far in present else 'new' if near in present else 'old' if far in present else 'neither',u))
            z=d[d.main&(d.world==w)&(d.id==i)]
            assert counts==Counter(zip(z.type,z.order,z.direction))
        print(w,'changed states at seed 0',sum(changes),len(changes))
    keys=['world','type','when','available']
    save(pd.DataFrame(rows,columns=keys+['newer']).groupby(keys).newer.agg(['sum','size','mean']).reset_index(),'available')
if __name__=='__main__':check()
