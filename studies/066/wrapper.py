from pathlib import Path
import mind66, pickle, csv
from live import World,sense
with open('wrapper.csv','w') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(['arm','engine','wrapperBefore','wrapperAfter','same'])
    with sorted(Path('../061/raw').glob('[0-9]*.pkl'))[0].open('rb') as source:
        snap,_=pickle.load(source)
    scene=World.from_snapshot(snap)
    try:obs=sense(scene,scene.beings['guest'])
    finally:scene.close()
    obs.elapsed=None
    for name in sorted(s for s in vars(mind66) if s.startswith(('K1','K2'))):
        new=getattr(mind66,name)
        m=new();before=len(m.state())
        a=m.act(obs)
        n=new();n.restore(m.state())
        assert m.state()==n.state() and len(m.engine.state())==2949
        assert len(m.state())==3130
        w.writerow([name,len(m.engine.state()),before,len(m.state()),1])
