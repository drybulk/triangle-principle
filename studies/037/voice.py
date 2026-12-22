"""Condition on the voice of the last incident edge in the chorales."""
from sample import *
from match import *
def voices():
    lookup={}
    for w,i,L,t,x in inputs():
        if w!='bach':break
        for j,u in enumerate(t,1):
            m=defaultdict(set)
            for idx,(a,b) in enumerate(zip(x[j-1],x[j])):
                if a!=b and 'rest' not in (a,b):
                    m[a,b].add(idx);m[a].add(idx);m[b].add(idx)
            lookup[i,u]=m
    d=pd.read_pickle('bach.pkl')
    d=d[d.r!=3].copy()
    d['voice']=[int(bool(lookup[i,t][b,c]&lookup[i,t-age][a])) for i,t,b,c,a,age in d[['id','t','b','c','a','age']].itertuples(index=False,name=None)]
    out=[]
    for v,z in d.groupby('voice'):
        for mode in ['exact','scene']:
            for a in stats(z,designs[mode]):out.append(dict(voice=v,mode=mode,**a))
    save(out,'voice')
if __name__=='__main__':voices()
