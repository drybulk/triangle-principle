"""Fresh ordered-pair names. Observation stops before the next complete tick if large."""
from fork15 import *

def run(mode,kind,ttl,steps=8):
    g,f=init(mode)
    g=dict.fromkeys(g,ttl) if ttl==1 else g
    depth={x:0 if isinstance(x,str) else 1 for e in g for x in e}
    for j in range(1,steps+1):
        if len(g)>20000:return
        def name(a,b):
            if kind=='rect':
                # Endpoint projection is a DIFFERENT naming law.
                a=a if isinstance(a,str) else a[0]
                b=b if isinstance(b,str) else b[1]
            u=(a,b)
            depth[u]=1+max(depth[a],depth[b])
            return u
        w=tri(g,f);h={(a,c) for a,b,c in w}
        extra=set();new=h-g.keys()
        if kind!='pulse':
            for a,b,c in w:
                if (a,c) in new:
                    i,l=write(a,b,c,name)
                    extra.update(i);extra.update(l)
        extra={e for e in extra if e[0]!=e[1]}
        g,f=advance(g,h|extra,ttl)
        nodes={x for e in g for x in e}
        yield (len(nodes),max([depth[x] for x in nodes],default=0),len(g),len(f),len(w),len(new),len(extra),len(project(new)),project(w),project(g),project(f),project(new))
if __name__=='__main__':
    with open(here/'tower.csv','w') as file:
        print('law,k,mode,t,nodes,depth,g,f,W,novel,extra,new_base,diff_W,diff_G,diff_F,diff_new',file=file)
        for kind,k in [('free',1),('free',8),('pulse',8),('rect',8)]:
            for i,(l,r) in enumerate(zip(run('G',kind,k),run('c#',kind,k)),1):
                for label,x in [('G',l),('c#',r)]:
                    print(kind,k,label,64+i,*x[:8],*(len(a^b) for a,b in zip(l[8:],r[8:])),sep=',',file=file,flush=True)
                    if kind=='free':assert x[1]==i+1 and x[2]>=2**i
