"""Restore paired wrappers at real encounters, intervene only in empty comparisons."""
from pathlib import Path
import csv,pickle
import mind64
from live import World,sense
rows=[]
for p in sorted(Path('../061/raw').glob('[0-9]*.pkl')):
    with p.open('rb') as f:snap,states=pickle.load(f)
    w=World.from_snapshot(snap)
    try:obs=sense(w,w.beings['guest'])
    finally:w.close()
    for name,s in states.items():
        if name[1] not in '67' or 'missConfirm' not in name:continue
        ref=None
        for k in range(3):
            m=getattr(mind64,'M'+str(10*k+int(name[1]))+name.split('Confirm')[1])()
            m.restore(s)
            assert len(m.state())==3130 and len(m.engine.state())==2949
            x,j,z=m.engine.decision(obs,m.number(obs))
            report=(x,j,z,m.state())
            if not k:ref=report
            # Nonempty S or zero demotions on both writes guarantees no intervention.
            if x or not z[5]:
                assert ref==report
                rows.append((p.stem,name,k,int(bool(x)),int(ref==report)))
assert rows
with open('invariant.csv','w') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow('scene arm k input identical'.split());w.writerows(rows)
# Repeated observation from reset. Actions can themselves acquire C.
# Compare from the identical incoming wrapper each tick, continuing the baseline.
def targets(state):
    import struct
    raw=pickle.loads(state)['engine']
    _,F,d,L=(struct.unpack('<40Q',raw[j:j+320]) for j in range(0,1280,320))
    return sum((d[b]&L[b]&~F[b]&
                sum(1<<c for c in range(39) if any(a!=c and F[a]&(1<<b) for a in range(39)))).bit_count()
               for b in range(39) if d[b]&L[b])
with open('silence.csv' ,'w') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(['mode','t','emptyDown','netDown','identical'])
    for mode in (6,7):
        agents=[getattr(mind64,f'M{10*k+mode}OFF')() for k in range(3)]
        for t in range(64):
            outs=[]
            state=agents[0].state()
            for m in agents:
                m.restore(state)
                x,j,z=m.engine.decision(obs,0.)
                assert not x
                outs.append((j,z,m.state()))
            assert outs[1]==outs[2]
            n=targets(state)
            assert (not n)==(outs[0]==outs[1])
            w.writerow([mode,t,n,outs[1][1][5]-outs[0][1][5],int(outs[0]==outs[1])])
