"""Replay the gate's seed in-process to count transitions, without editing the gate."""
import csv
import json
import sys
from pathlib import Path
from madang.world import World
from madang.mind import LocalBody
from tri47 import World47,Pin47,Active47,motor

def run(cls):
    world=World(seed=5,sounds=True)
    body=LocalBody("guest",world,cls.senses)
    mind=cls()
    ctrl=Pin47()
    act=None
    lost=promote=peak=longest=edges=disagree=0
    for tick in range(1000):
        obs=body.step(act)
        assert obs.elapsed in (None,1)
        v=mind.observe(obs)
        act=motor(v)
        edges+=v[5]
        lost+=v[0]
        promote+=v[1]
        peak=max(peak,v[2])
        longest=max(longest,v[4])
        disagree+=act!=ctrl.act(obs)
        assert len(mind.state())==2882
    world.close()
    path=Path(cls.__name__+".json")
    if path.exists():
        check=json.loads(path.read_text())
        assert check["ok"] and obs.chain in check["life"]["what"]
    return cls.__name__,obs.chain,edges,promote,lost,peak,longest,disagree,len(mind.state())

if __name__=="__main__":
    import multiprocessing
    with multiprocessing.Pool(3) as pool:
        rows=pool.map(run,(World47,Pin47,Active47))
    with open("audit.csv","w",newline="") as f:
        w=csv.writer(f,lineterminator="\n")
        w.writerow(("engine","chain","inputs","promote","demote","peakG","peakL","movesDifferentFromPinOnSameStream","bytes"))
        w.writerows(rows)
    print(rows)
