from verify import *
def trace(kind,cut):
    h=deque([set()]*4,maxlen=4)
    tr=list(play(SONGS[9]))
    if kind=='reverse':
        tr[137],tr[139]=tr[139],tr[137]
    if kind=='pair':
        tr[137][2].remove(('g','f'));tr[139][2].remove(('f','e'))
        tr[137][2].add(('f','e'));tr[139][2].add(('g','f'))
    if kind=='join':
        tr[139][2].update(tr[137][2]);tr[137][2].clear()
    edge={('g','e'),('g','a'),('g','c'),('c','e'),('g','f'),('f','e'),('e','a')}
    a=[]
    for t,(_,_,o) in enumerate(tr[:144],1):
        if t==141 and kind=='restore':h[0]=h[0]|{('g','c')}
        g,w=read(h,True)
        if t==142 and cut==2:w.discard(('g','e','a'))
        if t==141 and cut==1:w.discard(('g','f','e'))
        a.append((g,w,h[-1],o))
        step(h,w,o)
    return a
for k in ['normal','reverse','pair','join','restore']:
    a=trace(k,False);b=trace(k,True)
    print(k,'141',sorted(w for w in a[140][1] if w[::2]==('g','e')),'G diff', [sorted(a[j][0]-b[j][0]) for j in range(141,143)],'144 hit',a[143][3]&(a[143][0]-b[143][0]))
    if k=='normal':
        for e in [('c','e'),('g','c')]:
            print(e,[j for j,(_,_,f,o) in enumerate(a[:141]) if e in f][-4:],e in a[140][0],e in a[140][2])
        assert a[141][0]-b[141][0]=={('g','e')} and ('g','a') in a[142][0]-b[142][0]
    if k=='restore':assert a[141][0]==b[141][0]
a=trace('normal',0);b=trace('normal',2)
print('third',sorted(w for w in a[142][1] if w[::2]==('g','b')),a[143][3]&(a[143][0]-b[143][0]))
for k in ['normal','reverse','pair','join']:
    a=trace(k,0)
    print(k,[(p in a[140][0],p in a[140][2]) for p in [('g','f'),('f','e'),('g','e')]],('g','b') in a[143][0])
a=trace('pair',0)
print('reactivation',sorted(w for w in a[139][1] if w[::2]==('f','e')))
for k in [0,1,2]:
    a=trace('normal',k)
    print(k, sorted(w for w in a[142][1] if w[::2]==('g','b')))
