"""Transport probe only. The same graph runs at each world tick."""
import ctypes as c
from pathlib import Path
from madang.mind import Mind

lib=c.CDLL(str(Path(__file__).with_name("graph.so")))
lib.advance.argtypes=[c.c_void_p,c.c_char_p,c.c_int,c.c_int,c.c_int,c.c_int,c.POINTER(c.c_int)]
lib.advance.restype=None
WIDTH=lib.graph_bytes()

class Probe(Mind):
    senses=("body","hearing")
    policy=None
    def __init__(self):
        self.graph=c.create_string_buffer(WIDTH)
        self.sound=self.speed=-1

    def state(self):
        return self.graph.raw+bytes((self.sound+1,self.speed+1))

    def restore(self,state):
        if len(state)!=WIDTH+2:
            raise ValueError("incompatible triangle state")
        self.graph.raw=state[:-2]
        self.sound,self.speed=state[-2]-1,state[-1]-1

    def observe(self,obs):
        hearing=obs["hearing"]
        elapsed=max(1,obs.elapsed or 0,len(hearing))
        end=17+max(0,min(8,round(2*float(obs["body"][0]))+4))
        stats=(c.c_int*8)()
        for j in range(elapsed):
            index=j+len(hearing)-elapsed
            sound=int(hearing[index])//16 if index>=0 else -1
            speed=end if j+1==elapsed else -1
            lib.advance(self.graph,self.policy,self.sound,sound,self.speed,speed,stats)
            self.sound,self.speed=sound,speed
        return tuple(stats)

    def act(self,obs):
        return motor(self.observe(obs))

def motor(stats):
    # Deterministic projection for testing replay and serialization only.
    return {"move":[0.5,0.5*(stats[3]%3-1)]}

class Pin(Probe):
    policy=b"pin"
class CueC(Probe):
    policy=b"cueC"
class MissC(Probe):
    policy=b"missC"
class AbsentC(Probe):
    policy=b"absentC"
