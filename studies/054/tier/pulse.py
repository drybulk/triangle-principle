"""Common sensory replay after one actual bend+use intervention at t=1000."""
import csv,pickle,ctypes as ct
from pathlib import Path
from madang.world import World
from examples.track1_wrapper import Track1Mind
from mind54 import Engine,MOVES
from live import sense
from food import _empty
force=ct.CDLL(str(Path('force.so').resolve())).commit
force.argtypes=[ct.c_void_p,ct.c_char_p,ct.c_uint64,ct.c_int]
force.restype=None

def pulse(path,placed):
    arm,seed,_=path.stem.split('-')
    with path.open('rb') as f:snap,state,_,_=pickle.load(f)
    w=World.from_snapshot(snap);b=w.beings['guest']
    try:
        _empty(w,b,placed)
        pair=[Track1Mind(Engine(arm),signal_enabled=v) for v in (True,False)]
        for m in pair:m.restore(state)
        for t in range(33):
            obs=sense(w,b)
            rows=[]
            for m in pair:
                e=m.engine
                before=e.graph.raw
                sig=m.number(obs)
                if not t:assert not sig
                mask,tie,r=e.decision(obs,sig)
                if not t:
                    e.graph.raw=before
                    force(e.graph,e.arm,mask,4)
                rows.append((sig,mask,tie,*r[:4]))
            if not t:assert pair[0].state()==pair[1].state()
            assert rows[0][2]==rows[1][2] and rows[0][1]&~96==rows[1][1]
            a=4 if not t else rows[0][3]
            eaten=sum(x['event']=='eat' for x in w.step({'guest':MOVES[a-1].copy()}))
            yield [arm,seed,int(placed),t,a,eaten,*rows[0],*rows[1][3:]]
    finally:w.close()

with open('pulse.csv','w') as f:
    o=csv.writer(f,lineterminator='\n')
    o.writerow('arm,seed,placed,lag,executed,eat,signal,mask,tie,on,plus,minus,ties,off,offPlus,offMinus,offTies'.split(','))
    for path in sorted(Path('raw').glob('*-1000.pkl')):
        if path.name.startswith('random'):continue
        for present in (0,1):o.writerows(pulse(path,present));f.flush()
