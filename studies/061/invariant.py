"""Wrapper-level zero-target trials from unmodified ON and OFF histories."""
from approach import *
def run():
    counts={}
    for p in sorted(Path('raw').glob('[0-9]*.pkl')):
        with p.open('rb') as f:snap,states=pickle.load(f)
        w=World.from_snapshot(snap)
        try:obs=sense(w,w.beings['guest'])
        finally:w.close()
        for arm,state in states.items():
            a=getattr(mind60,arm)();a.restore(state)
            b=getattr(mind60,arm)();b.restore(state)
            assert len(state)==3130 and len(b.engine.state())==2949
            x,t,z=a.engine.decision(obs,a.number(obs))
            y,j,r=b.engine.decision(obs,b.number(obs))
            # Turn on the 45-only read mask. If a C is open, use the native
            # without-45 command and replay the transition with that command.
            assert not z[16] and not z[19]
            masked=r[19] or r[0]
            b.engine.graph.raw=pickle.loads(state)['engine'][:2880]
            s=graph_step(b.engine.graph,b.engine.arm,y,j,b.engine.mode,masked)
            assert (x,t,z)==(y,j,s) and a.state()==b.state()
            counts[arm]=counts.get(arm,0)+1
    assert sum(counts.values())==153
    save('invariant.csv',[dict(arm=k,zero_target=v,identical=v) for k,v in sorted(counts.items())])
if __name__=='__main__':run()
