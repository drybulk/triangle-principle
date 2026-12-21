"""Hold every incidence edge fixed. Select subsets of actual co-producers."""
from fork15 import *
from itertools import combinations
def response(g,f,x,z,ys,chosen):
    extra=set()
    for y in ys:
        i,j=write(x,y,z)
        extra.update(i)
        if y in chosen:extra.update(j)
    g=g|dict.fromkeys(extra,8);f=f|extra
    w1=tri(g,f)
    h={(a,c) for a,b,c in w1}
    # The incidence edges are fixed and all names were fresh.
    assert {y for y in ys if (y,(x,z)) in h}==set(chosen)
    g,f=advance(g,h)
    w2=tri(g,f)
    a={(i,k) for i,j,k in w2}
    return project(a),project(a-g.keys()),project(tri(*advance(g,a)))

def search():
    for s in SONGS:
        g,f={},set()
        for t,_,obs in play(s,4):
            w=candidates(g,f,{})
            after,h,_=apply(g,{},w,obs)
            for x,z in sorted(h-g.keys()-obs):
                ys=sorted(w[x,z])
                if len(ys)!=3:continue
                groups=[ss for k in range(1,4) for ss in combinations(ys,k)]
                rows=[response(after,h,x,z,ys,ss) for ss in groups]
                if len(set(y[2] for y in rows[3:]))>=2 and len(set(y[1] for y in rows[3:]))>=2:
                    print(s['id'],t,x,z,ys,len(after),len(h))
                    with open(here/'subsets.csv','w') as file:
                        print('song,t,x,z,pivots,chosen,F_diff,new_diff,W_diff',file=file)
                        for ss,data in zip(groups,rows):
                            print(s['id'],t,x,z,' '.join(ys),' '.join(ss),*(len(a^b) for a,b in zip(data,rows[-1])),sep=',',file=file)
                            print(ss,data[1]^rows[-1][1])
                    return
            g,f=after,h

def cuts():
    g,f=before()
    i,j=write('g','G','E');k,l=write('g','c#','E')
    ports=sorted(i|k,key=str)
    def trace(edges):
        a=g|dict.fromkeys(edges,8);b=f|edges
        ws=tri(a,b)
        u,v=advance(a,{(x,z) for x,y,z in ws})
        w2=tri(u,v)
        n={(x,z) for x,y,z in w2}
        return project(n-u.keys()),project(tri(*advance(u,n)))
    with open(here/'cuts15.csv','w') as file:
        print('entry_x,entry_G,exit,new_GF,W_GEF',file=file)
        for mask in range(8):
            edges={(('G','E'),('g','E'))}
            for i,e in enumerate([('g',('g','G')),('G',('G','E')),(('g','E'),'E')]):
                if mask>>i&1:edges.add(e)
            b,w=trace(edges)
            print(*(mask>>i&1 for i in range(3)),int(('G','F') in b),int(('G','E','F') in w),sep=',',file=file)
    assert trace(ports_set:=(set(ports)|j))[0]=={('G','F')}
    assert trace(ports_set-{(('G','E'),('g','E'))})[0]==set()
if __name__=='__main__':cuts();search()
