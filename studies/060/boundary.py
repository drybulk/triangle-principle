import csv,pickle,ctypes as ct
from pathlib import Path
from collections import defaultdict
import mind60
lib=ct.CDLL(str(Path('tmp/view.so').resolve()))
lib.view.argtypes=[ct.c_void_p,ct.c_char_p,ct.c_int,ct.c_uint64,ct.POINTER(ct.c_uint64)]
lib.view.restype=None
def inspect(m,mask):
    v=(ct.c_uint64*17)()
    e=m.engine
    lib.view(e.graph,e.arm,e.mode,mask,v)
    return tuple(v[:8]),tuple(v[8:16]),int(v[16])
with open('causal_probe.csv') as f:r=list(csv.DictReader(f))
records=defaultdict(list)
for row in r:
    if row['arm'].endswith('ON'):
        records[tuple(row[k] for k in ('group','seed','t','arm'))].append(row)
with open('boundary.csv','w') as f:
    out=csv.writer(f,lineterminator='\n')
    out.writerow('group seed t arm change nonempty bothSignsEqual stateDiff voteDiff actDiff pathsPresent pathsRemoved pathSetDiff pathAnyDiff posPresent posRemoved negPresent negRemoved quietC'.split())
    prev=''
    for (idx,seed,t,arm),(p,q) in sorted(records.items()):
        fn=f'raw/{idx}-{seed}-{t}.pkl'
        if fn!=prev:
            with open(fn,'rb') as src:_,states=pickle.load(src)
            prev=fn
        m=getattr(mind60,arm)();m.restore(states[arm])
        assert p['remove']=='0' and q['remove']=='1'
        a,b=int(p['mask']),int(q['mask'])
        h,x,pre=inspect(m,a);k,y,_=inspect(m,b)
        eq=not ((a^b)&96)
        if eq and ("absent" in arm or not pre):assert h==k
        vote=any(p[key]!=q[key] for key in ['pos','neg'])
        if h==k:assert not vote and p['action']==q['action']
        # One bit per action. A path can be open even without a vote at the original hub.
        def signs(v):
            return [sum(1<<j for j in range(4) if v[2*j+k]) for k in range(2)]
        px,nx=signs(x);py,ny=signs(y)
        out.writerow([idx,seed,t,arm,int(a!=b),int(bool(a)==bool(b)),int(eq),int(h!=k),int(vote),int(p['action']!=q['action']),sum(w.bit_count() for w in x),sum(w.bit_count() for w in y),int(x!=y),int(any(bool(v)!=bool(w) for v,w in zip(x,y))),px,py,nx,ny,pre])
