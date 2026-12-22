from cuts import *
def step(g,f,o,m):
    p=[0]*N;used=p.copy()
    for a in range(1,N):
        for b in bits(f[a] if m==1 else g[a]):
            cs=(g[b] if m==1 else g[b]^f[b] if f[a]>>b&1 else f[b])&~(1<<a)
            if not cs:continue
            p[a]|=cs;used[a]|=1<<b;used[b]|=cs
    return [(v&~used[i] if m==3 else v)|o[i] for i,v in enumerate(p)],p
def run(s,m,ts):
    seq=[{(names.index(a),names.index(b)) for a,b in o} for _,_,o in play(s)]
    hist=[[0]*N for _ in range(8)]
    g=f=hist[-1];out={}
    for j,o in enumerate(seq*3):
        pass0,t=divmod(j+1,len(seq))
        v,p=step(g,f,pack(o),m)
        if t+1 in ts and pass0<3:
            out[pass0+1,t+1]=g,f,seq[t-2],list(map(lambda q:reduce(or_,q),zip(*hist[:-1]))),o,p,seq[t]
        hist=hist[1:]+[v];g=list(map(lambda q:reduce(or_,q),zip(*hist)));f=v
    return out
targets=defaultdict(list)
for r in csv.DictReader(open('details.csv')):
    if r['recent']=='1' and r['same']=='0':targets[int(r['song']),int(r['mode'])].append(r)
with open('recent.csv','w') as fp:
    w=csv.writer(fp,lineterminator='\n')
    w.writerow('song mode pass t u D eligible erased keptG jointD jointPreservesG'.split())
    for (i,m),rows in targets.items():
        states=run(SONGS[i-1],m,{int(r[k]) for r in rows for k in ['t','u']})
        for r in rows:
            p,t,u=map(int,[r['pass'],r['t'],r['u']])
            a,b=states[p,t],states[p,u]
            def H(q,y):return sum(q[x]>>z&1 for x,z in y)
            def margin(x,y,q):return H(q,x[-1])-H(q,y[-1])
            d=margin(a,b,a[5])+margin(b,a,b[5])
            assert d==int(r['Pown'])-int(r['Pcross'])
            count=zero=keep=0;joint=d;preserve=1
            if d:
                for x,y in ((a,b),(b,a)):
                    g,f,obs,old,o,prop,_=x
                    labels=(x[-1]-y[-1]) if d>0 else (y[-1]-x[-1])
                    activations=set()
                    for l,z in labels:
                        if not (prop[l]>>z&1) or y[5][l]>>z&1:continue
                        for j in bits(g[l]):
                            if not g[j]>>z&1:continue
                            if m==1:
                                if f[l]>>j&1:activations.add((l,j))
                            elif ((f[l]>>j)^(f[j]>>z))&1:activations.add((l,j) if f[l]>>j&1 else (j,z))
                    h=f.copy()
                    for l,z in activations-obs:h[l]&=~(1<<z)
                    store=[q|v for q,v in zip(old,h)]
                    _,pred=step(store,h,pack(o),m)
                    joint+=margin(x,y,pred)-margin(x,y,prop)
                    preserve*=int(store==g)
                    for l,z in activations-obs:
                        h=f.copy();h[l]&=~(1<<z)
                        store=[q|v for q,v in zip(old,h)]
                        _,pred=step(store,h,pack(o),m)
                        count+=1
                        if d+margin(x,y,pred)-margin(x,y,prop)==0:
                            zero+=1;keep+=int(store==g)
            w.writerow([i,m,p,t,u,d,count,zero,keep,joint,preserve])
