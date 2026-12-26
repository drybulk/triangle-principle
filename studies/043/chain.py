"""Recheck each positive joint dependency by two separate triangle deletions."""
from verify import *
from types import SimpleNamespace
def test(r):
    tr=list(play(SONGS[r.song-1],r.rate))
    H=deque([set()]*r.k,maxlen=r.k)
    for t,j,o in tr[:r.t-1]:step(H,read(H,r.xor)[1],o)
    def branch(omit):
        h=H.copy()
        for t,j,o in tr[r.t-1:r.target-1]:
            g,w=read(h,r.xor)
            if t in omit:w.remove(omit[t])
            if t==r.t+1:z=g,w
            step(h,w,o)
        return z,set.union(*h)&tr[r.target-1][2]
    (g,w),a=branch({})
    (_,v),b=branch({r.t:(r.a,r.b,r.c)})
    hits=[]
    for tri in sorted(w-v):
        if tri[::2] in g:continue
        _,c=branch({r.t+1:tri})
        for e in sorted(a-b-c):hits.append(dict(song=r.song,rule='XOR' if r.xor else 'G3',k=r.k,t=r.t,
           first='>'.join([r.a,r.b,r.c]),second='>'.join(tri),target=r.target,actual='>'.join(e),past=r.base,normal=r.one,cut=r.cutOne))
    assert hits
    return hits
if __name__=='__main__':
    z=pd.read_csv('hit.csv').query('rate==4 & chain>0')
    d=pd.DataFrame(sum([test(SimpleNamespace(**r)) for r in z.to_dict('records')],[]))
    d.to_csv('chain.csv',index=False)
    print(len(d),d.song.nunique(),len(d.drop_duplicates(['song','target','actual'])))
