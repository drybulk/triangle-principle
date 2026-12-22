"""Match identical late edge, same three symbols, same unit, no recent closing edge.
Only exposure to the earlier premise differs by design. Other history is free."""
from observe import *
from tables import pd,save,np
def run(name,L):
    for i,ts,x in worlds(name):
        seq=render(name,ts,x)
        idx=defaultdict(list);edges=defaultdict(list)
        for j,(t,o) in enumerate(seq):
            for e in o:idx[e].append(j);edges[e].append(t)
        def before(e,t):
            u=edges.get(e,[])
            k=bisect_right(u,t)
            return u[k-1] if k else -10**8
        def after(e,t):
            u=edges.get(e,[])
            k=bisect_right(u,t)
            return u[k] if k<len(u) else 10**8
        motifs={(typ,a,b,c,r) for _,typ,a,b,c,r,*_ in observe(seq,ts[-1],L) if r}
        for typ,a,b,c,r in sorted(motifs):
            e,f={'chain':((a,b),(b,c)),'out':((b,a),(b,c)),'in':((a,b),(c,b))}[typ]
            if r==2:e,f=f,e
            near,far=(c,a) if r==1 else (a,c)
            z=[Counter(),Counter()]
            for j in idx[f]:
                t,o=seq[j]
                if t+L>ts[-1] or e in o or max(before((a,c),t),before((c,a),t))>=t-L:continue
                p=z[int(before(e,t)>=t-L)]
                p['n']+=1
                u=after((near,far),t);v=after((far,near),t)
                if min(u,v)>t+L:continue
                if u==v:p['tie']+=1;continue
                p['new' if u<v else 'old']+=1
                p['later']+=int(min(u,v)!=seq[j+1][0])
            assert z[1]['n']
            if not z[0]['n']:continue
            yield dict(world=name,id=i,type=typ,a=a,b=b,c=c,order=r,**{k+str(j):p[k] for j,p in enumerate(z) for k in ['n','new','old','later','tie']})
def report():
    x=pd.DataFrame([r for w,l in LENGTH.items() for r in run(w,l)])
    out=[]
    for (w,k,r),d in x.groupby(['world','type','order']):
        row=dict(world=w,type=k,order=r,groups=len(d),units=d.id.nunique())
        for j in '01':
            for a in ['new','old','later','tie']:
                row[a+j]=(d[a+j]/d['n'+j]).mean()
            row['n'+j]=d['n'+j].sum()
            row['p'+j]=row['new'+j]+row['old'+j]+row['tie'+j]
        for v in ['p','later']:
            diff=row[v+'1']-row[v+'0']
            row['diff'+v]=diff
            assert abs(diff)<=1
        out.append(row)
    save(pd.DataFrame(out),'last.csv'.split('.')[0])
if __name__=='__main__':report()
