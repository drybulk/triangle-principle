"""Track the only original opportunity where the eight query edges diverge."""
from approach import *
rows=[r for r in read('approach.csv') if r['arm'].endswith('ON') and r['state']=='True']
assert len(rows)==1
r=rows[0]
arm=r['arm']
states=[pickle.load(p.open('rb'))[1][arm] for p in Path('raw').glob(f"pre-{r['seed']}-{r['t']}-*.pkl") if arm in pickle.load(p.open('rb'))[1]]
assert len(states)==1
def pivots(raw,a,y):
    g=struct.unpack('<160Q',raw[:1280])
    return ' '.join(str(b) for b in range(39) if g[a]>>b&1 and g[b]>>y&1 and (g[40+a]>>b^g[40+b]>>y)&1)
out=[]
trace=[]
for key in ('present','removed'):
    m=getattr(mind60,arm)();m.restore(states[0]);e=m.engine
    for s in read('approach.csv'):
        if any(s[j]!=r[j] for j in ('seed','t','arm')):continue
        x=int(s[key]);z,_=inspect(e,x)
        e.seed=advance(e.seed)
        before=e.graph.raw
        o=graph_step(e.graph,e.arm,x,e.seed>>30,e.mode,int(s['move']) or -1)
        assert o[0]==int(s['act' if key=='present' else 'alt'])
        for stage,raw in [("before",before),("after",e.graph.raw)]:
            trace.append(dict(branch=key,j=s["j"],stage=stage,remaining=raw[1280+4*40+5]&127,via45=pivots(raw,4,5)))
        for i,b in enumerate(z):
            out.append(dict(branch=key,j=s['j'],a=i//2+1,y=5+i%2,code=b,via=pivots(before,i//2+1,5+i%2),pos=o[1],neg=o[2],cmd=o[0]))
save('encounter.csv',out)
for l,r in zip(out[:32],out[32:]):
    if l['code']!=r['code']:print(l,r)
save('expiry.csv',trace)
