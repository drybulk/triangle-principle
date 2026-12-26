from verify import *
def check(swap,cut):
    tr=list(play(SONGS[0]))
    if swap:tr[27],tr[29]=tr[29],tr[27]
    h=deque([set()]*4,maxlen=4)
    rows=[]
    for t,(_,_,o) in enumerate(tr[:33],1):
        g,w=read(h,False)
        rows.append((g,h[-1],w))
        if cut and t==31:w.remove(('c','B','e'))
        step(h,w,o)
    return rows
x=check(False,False);y=check(True,False);z=check(False,True)
assert x[30][0]==y[30][0] and x[30][1]!=y[30][1]
assert ('c','e') in x[31][0]-y[31][0] and ('c','d') in x[32][0]-z[32][0]
for v in (x,y,z):
    print([e in v[30][1] for e in [('c','B'),('B','e')]],('c','e') in v[31][0],('c','d') in v[32][0])
