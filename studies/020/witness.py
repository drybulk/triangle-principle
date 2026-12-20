from run import *
def sub(g,h):return tuple(x&~y for x,y in zip(g,h))
def edges(g,v):
    return {(v[i],v[j]) for i,row in enumerate(g) for j in bits(row)}
def show(song=37,tick=20,rate=4):
    _,_,row,v,s=next(item for item in samples(rate) if item[:2]==(song,tick))
    g,f=s
    print('row',row,'stored',sorted(edges(g,v)),'active',sorted(edges(f,v)))
    ref=orbit(s)
    for n,(h,a) in enumerate(ref[0]):
        if n:
            old,prev=ref[0][n-1]
            G,F=edges(old,v),edges(prev,v)
            print(n,[(x,sorted(y for u,y in F if u==x and (y,z) in G),z)
                     for x,z in sorted(edges(sub(h,old),v)) if x in ('G#','d')])
    for name,target in [('G#','d'),('d','G#')]:
        x,y=v.index(name),v.index(target)
        for label,alt in [('remove',orbit(remove(s,x))),('direct',orbit(s,(x,y,g[x])))]:
            print(name,label,'final missing',sorted(edges(sub(ref[0][-1][0],alt[0][-1][0]),v)))
            for j in range(1,max(ref[1],alt[1])+2):
                miss=edges(sub(at(ref,j)[1],at(alt,j)[1]),v)
                print(j, sorted(e for e in miss if e[0]==target))
if __name__=='__main__':show()
