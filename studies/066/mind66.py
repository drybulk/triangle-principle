from mind60 import Engine, Trial, Track1Mind, quantize, advance, MOVES, ct, Path
lib=ct.CDLL(str(Path(__file__).parent/'tmp'/'fold.so'))
lib.proposal.argtypes=[ct.c_void_p]+[ct.c_int]*6+[ct.c_char_p,ct.c_uint64,ct.c_int]
class Fold(Engine):
    def act(self,obs,signal=0.):
        q=quantize(obs)
        x=32 if signal>0 else 64 if signal<0 else 0
        if self.ready:
            for i,(v,u) in enumerate(zip(q,self.previous)):
                if v!=u:x|=1<<(7+2*i+int(v<u))
        self.previous=q
        self.ready=True
        self.seed=advance(self.seed)
        pick=lib.proposal(self.graph,39,len(MOVES),5,6,self.mode,self.kind,self.arm,x,self.seed>>30)
        return MOVES[pick-1].copy()
class Test(Trial):
    def __init__(self):
        engine=Fold(self.policy)
        engine.kind=self.kind
        Track1Mind.__init__(self,engine,signal_enabled=True)
        assert len(engine.state())==2949
for k in [1,2]:
    for m in [6,7]:
        for arm in ['missConfirm','absentConfirm']:
            name=f'K{k}M{m}{arm}'
            globals()[name]=type(name,(Test,),dict(policy=str(m)+arm,kind=k))
