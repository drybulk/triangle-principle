"""Verify every retained row by direct window search. Test alternative clocks."""
from sample import *
from match import *
from bisect import bisect_left,bisect_right

def verify(d,ts,x,w,L):
    ts=[-10**9]+ts
    e=edges(w,x)
    clock={}
    for t,z in d.groupby('t',sort=False):
        j=bisect_left(ts,t); lo=bisect_left(ts,t-L);hi=bisect_right(ts,t+L)
        history=[(h,p) for h in range(lo,j+1) for p in e[h]]
        onsets=defaultdict(list)
        for h in range(lo,j+1):
            for a in set(x[h]):onsets[a].append(ts[h])
        nexts={}
        for h in range(j+1,hi):
            for a,b in e[h]:
                nexts.setdefault((a,b),h);nexts.setdefault((b,a),h)
        for k,a,b,c,r,age,steps,lag,orient,delay,im,both in z[['a','b','c','r','age','steps','lag','orient','delay','im','both']].itertuples(name=None):
            assert (b,c) in e[j] and both==int(a in x[j]) and len({a,b,c})==3
            past=[(h,p) for h,p in history if a in p]
            assert not any(c in p for _,p in past)
            pre=[(h,p) for h,p in past if b in p]
            assert r==(1 if pre else 2 if past else 3)
            if r==3:assert not onsets[a]
            if pre:
                u=pre[-1][0]
                assert u<j and t-ts[u]==lag and orient==((a,b) in e[u])+2*((b,a) in e[u])
            if past:assert t-ts[past[-1][0]]==age and j-past[-1][0]==steps
            f=nexts.get((a,c),j)
            assert ts[f]-t==delay and im==int(f==j+1)
            clock[k]=(t-onsets[a][-1] if onsets[a] else -1,len(onsets[a]))
    return pd.DataFrame.from_dict(clock,orient='index',columns=['sound','count'])

if __name__=='__main__':
    data={(v[0],v[1]):v for v in inputs()};out=[]
    for w,d in datasets():
        clocks=[]
        for i,v in d.groupby('id'):
            name,num,L,t,x=data[w,i]
            assert (w,i)==(name,num)
            clocks.append(verify(v,t,x,w,L))
        d=d.join(pd.concat(clocks))
        assert d.sound.notna().all()
        print(w,len(d),flush=True)
        d['soundBin']=d.sound//max(1,L//8)
        for name,keys in [('plain',[]),('sound',['sound']),('soundJoint',['soundBin','steps']),('count',['bin','steps','count']),('exactJoint',['age','steps']),('joint',['bin','steps'])]:
            y=d if name not in ('sound','soundJoint') else d[(d.sound>=0)|(d.r==3)]
            for a in stats(y,base+keys,True):out.append(dict(world=w,mode=name,**a))
    save(out,'sensitivity')
