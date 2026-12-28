from madang.world import World
from madang.senses import sense_body,sense_hearing,sense_objects
from mind58 import SENSES,pinON,cueConfirmON,missConfirmON,absentConfirmON
class Obs(dict):
    away=0
w=World(seed=3)
b=w.add_being('guest',senses=SENSES)
try:
    minds=[ctor() for ctor in (pinON,cueConfirmON,missConfirmON,absentConfirmON)]
    for t in range(8):
        objects,mask=sense_objects(w,b)
        obs=Obs(body=sense_body(w,b),hearing=[sense_hearing(w,b)],objects=objects,objects_mask=mask)
        obs.elapsed=1 if t else None
        for m in minds:
            act=m.act(obs)
            assert len(m.engine.state())==2949 and len(m.state())==3130
        w.step({'guest':act})
finally:
    w.close()
