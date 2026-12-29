from pathlib import Path
import mind60 as base
import ctypes as ct
lib=ct.CDLL(str(Path(__file__).parent/'tmp'/'policy.so'))
lib.decide.argtypes=base.lib.decide.argtypes
lib.decide.restype=None
class Engine(base.Engine):
    def decision(self,obs,signal):
        old=base.lib
        try:
            base.lib=lib
            return super().decision(obs,signal)
        finally:
            base.lib=old
class Test(base.Trial):
    def __init__(self):
        e=Engine(str(self.code%10)+'missConfirm')
        e.mode=self.code
        base.Track1Mind.__init__(self,e,signal_enabled=self.enabled)
for k in (0,1,2):
    for m in (6,7):
        for sig in ('ON','OFF'):
            name=f'M{10*k+m}{sig}'
            globals()[name]=type(name,(Test,),dict(code=10*k+m,enabled=sig=='ON'))
