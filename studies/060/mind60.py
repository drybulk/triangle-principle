import ctypes as ct
from pathlib import Path
import struct
import numpy as np
from madang.mind import Mind
from examples.track1_wrapper import Track1Mind

SENSES=('body','hearing','objects')
MOVES=({'move':[1.,0.]},{'look':[1.,0.]},{'look':[-1.,0.]},{'bend':1,'use':1})
lib=ct.CDLL(str(Path(__file__).with_name('graph.so')))
lib.decide.argtypes=[ct.c_void_p,ct.c_char_p,ct.c_uint64,ct.c_int,ct.c_int,ct.POINTER(ct.c_int),ct.c_int]
lib.decide.restype=None
def quantize(obs):
    b=obs['body']
    n=int(sum(obs['objects_mask']))
    return tuple(round(float(b[j])*8) for j in (0,3,4,7,8,9,10,11,12,13,14)) + (
        int(obs['hearing'][-1])//16 if len(obs['hearing']) else 16,
        *((n>>i)&1 for i in range(4)))
def advance(seed):
    # One fixed-width pseudo-random draw per decision, even when the winner is unique.
    return (1664525*seed+1013904223)&0xffffffff
def graph_step(g,arm,x,tie,mode=0,force=-1):
    out=(ct.c_int*21)()
    lib.decide(g,arm,x,tie,mode,out,force)
    return tuple(out)

class Engine(Mind):
    senses=SENSES
    def __init__(self,arm='pin',seed=54):
        self.arm=arm[1:].encode();self.mode=int(arm[0])
        self.graph=ct.create_string_buffer(2880)
        self.previous=(0,)*16
        self.ready=False
        self.seed=seed
    def state(self):
        return self.graph.raw+struct.pack('<16i?I',*self.previous,self.ready,self.seed)
    def restore(self,state):
        self.graph.raw=state[:2880]
        z=struct.unpack('<16i?I',state[2880:])
        self.previous,self.ready,self.seed=z[:-2],z[-2],z[-1]
    def decision(self,obs,signal):
        q=quantize(obs)
        mask=32 if signal>0 else 64 if signal<0 else 0
        if self.ready:
            for i,(v,u) in enumerate(zip(q,self.previous)):
                if v!=u: mask|=1<<(7+2*i+int(v<u))
        self.previous=q
        self.ready=True
        self.seed=advance(self.seed)
        tie=self.seed>>30
        stats=graph_step(self.graph,self.arm,mask,tie,self.mode)
        return mask,tie,stats
    def act(self,obs,signal=0.):
        return MOVES[self.decision(obs,signal)[2][0]-1].copy()

class Trial(Track1Mind):
    policy='pin'
    enabled=True
    def __init__(self):
        super().__init__(Engine(self.policy),signal_enabled=self.enabled)


for m in (0,5,6,7):
    for a in ('missConfirm','absentConfirm'):
        for sig in ('ON','OFF'):
            name='M'+str(m)+a+sig
            globals()[name]=type(name,(Trial,),dict(policy=str(m)+a,enabled=sig=='ON'))
