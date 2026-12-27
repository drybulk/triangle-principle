"""Recreate the gate's seed to audit actual state transitions on the same observation chain."""
import csv
import json
from pathlib import Path
from madang.world import World
from madang.mind import LocalBody
from tri52 import CueC, MissC, AbsentC, Pin, motor

def run(cls):
    world=World(seed=5,sounds=True)
    body=LocalBody("guest",world,cls.senses)
    mind=cls()
    ctrl=Pin()
    act=None
    lost=promote=peak=peakC=peakL=confirm=edges=disagree=0
    try:
        for tick in range(1000):
            obs=body.step(act)
            assert obs.elapsed in (None,1)
            v=mind.observe(obs)
            act=motor(v)
            edges+=v[5]
            lost+=v[0]
            promote+=v[1]
            peak=max(peak,v[2])
            peakC=max(peakC,v[4])
            peakL=max(peakL,v[6])
            confirm+=v[7]
            disagree+=act!=ctrl.act(obs)
            assert len(mind.state())==2882
            assert promote-lost-confirm==v[4]
    finally:
        world.close()
    check=json.loads(Path(cls.__name__+".json").read_text())
    assert check["ok"] and obs.chain in check["life"]["what"]
    assert sum(v["ok"] for k,v in check.items() if k!="ok")==9
    return cls.__name__,obs.chain,edges,promote,lost,confirm,peak,peakC,peakL,disagree,len(mind.state())

if __name__=="__main__":
    import multiprocessing
    with multiprocessing.Pool(3) as pool:
        rows=pool.map(run,(CueC,MissC,AbsentC))
    with open("audit.csv","w",newline="") as f:
        w=csv.writer(f,lineterminator="\n")
        w.writerow(("engine","chain","inputs","D_to_C","C_to_D","C_to_L","peakG","peakC","peakL","movesDifferentFromPinOnSameStream","bytes"))
        w.writerows(rows)
    print(rows)
