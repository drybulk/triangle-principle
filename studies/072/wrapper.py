from pathlib import Path
import mind72, pickle, csv
from live import World,sense
with open('wrapper.csv','w') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(['arm','engine','wrapperBefore','wrapperAfter','same'])
    scene=World(seed=3)
    scene.add_being("guest",senses=("body","hearing","objects"))
    try:obs=sense(scene,scene.beings['guest'])
    finally:scene.close()
    obs.elapsed=None
    for name in sorted(s for s in vars(mind72) if s.startswith(('K3',))):
        new=getattr(mind72,name)
        m=new();before=len(m.state())
        a=m.act(obs)
        n=new();n.restore(m.state())
        assert m.state()==n.state() and len(m.engine.state())==2949
        assert len(m.state())==3130
        w.writerow([name,len(m.engine.state()),before,len(m.state()),1])
