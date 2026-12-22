"""Recompute recent neighbors, elapsed volume, and first meeting directly."""
from compare38 import *
from bisect import bisect_right
def main():
    raw={(w,i):(L,ts,x) for w,i,L,ts,x in inputs()}
    output=[];cases=[]
    for w in works:
        d=pd.read_pickle(w+'.pkl')
        for i,z in d.groupby('id'):
            L,tt,x=raw[w,i];ts=[-10**9]+tt;es=edges(w,x)
            for r in z.itertuples():
                j=bisect_left(ts,r.t)
                first=bisect_left(ts,r.t-L)
                ns={v for e in es[first:j] for p in e if r.a in p for v in p if v!=r.a}
                assert ns==set(r.peers)|({r.b} if r.r==1 else set())
                assert r.volume==sum(map(len,es[j-r.steps+1:j+1]))
                assert (r.b,r.c) in es[j]
                end=bisect_right(ts,r.t+L)
                hit=next((k for k in range(j+1,end) if any(set(e)=={r.a,r.c} for e in es[k])),None)
                assert r.delay==(ts[hit]-r.t if hit else 0)
                if j+4<len(ts):
                    expected=not ({(r.a,r.c),(r.c,r.a)}&es[j+1]) and any({(r.a,r.c),(r.c,r.a)}&e for e in es[j+2:j+5])
                    assert r.four==expected
        output.append(dict(world=w,rows=len(d)))
        y=pairs(d,'share')
        for name,v in controls(y,'share'):
            if name!='sameDLocal':continue
            for r in v.itertuples():
                cases.append(dict(world=w,id=r.id,a=r.a,b=r.b,c=r.c,both=r.both,
                    d=' '.join(map(str,sorted(r.peers1&r.peers2))),t1=r.t1,t2=r.t2,age1=r.age1,age2=r.age2,
                    steps=r.steps1,density1=r.density1,density2=r.density2,delay1=r.delay1,delay2=r.delay2,
                    far=int(abs(r.t1-r.t2)>=r.far1 and r.phrase1!=r.phrase2)))
    pd.DataFrame(cases).to_csv('cases.csv',index=False)
    print(output)
if __name__=='__main__':main()
