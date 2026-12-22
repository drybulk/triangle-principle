from period import replay,SONGS,period,csv
out=[]
def freeze(g,f):
    seen={};w=[]
    for _ in range(1001):
        if f in seen:return period(w[seen[f]:])
        seen[f]=len(w)
        z={(a,b,c) for a,b in g for x,c in g if x==b and a!=c and (((a,b) in f)!=((b,c) in f))}
        w.append(z)
        f=frozenset((a,c) for a,b,c in z)
        if not f<=g:return 'new'
    return 'censored'
for i,k,v in [(2,4,1),(22,8,2),(24,4,1),(35,4,2),(43,8,3)]:
    start,s=replay(SONGS[i-1],v,k)
    for j,(g,f,w) in enumerate(s):
        p={(a,c) for a,b,c in w}
        assert p==s[(j+1)%len(s)][1]
        add=p-g
        used=set().union(*({(a,b) for a,b,c in r}|{(b,c) for a,b,c in r} for _,_,r in s))
        out.append(dict(song=i,k=k,voice=v+1,start=start,phase=j,G=len(g),F=len(f),W=len(w),birth=len(add),readLater=len(add&used),fixedG=freeze(g,f),add=str(sorted(add))))
with open('gate.csv','w') as f:
    w=csv.DictWriter(f,fieldnames=list(out[0]),lineterminator='\n');w.writeheader();w.writerows(out)
