import sys,csv,time,pickle
from pathlib import Path
from madang.world import World
from madang.senses import sense_body,sense_hearing,sense_rays
from mind54 import *
from examples.track1_wrapper import body_signal
import inspect

class Obs(dict):
    away=0

def sense(w,b):
    obs=Obs(body=sense_body(w,b),hearing=[sense_hearing(w,b)],rays=sense_rays(w,b))
    obs.elapsed=1 if w.tick else None
    return obs

def main(arm,seed,ticks,resume=False):
    assert inspect.signature(body_signal).parameters['low'].default is None
    w=World(seed=seed)
    b=w.add_being('guest',senses=SENSES)
    random=arm=='random'
    wrapper=Track1Mind(Engine('pin' if random else arm))
    rng=54
    raw=Path('raw');raw.mkdir(exist_ok=True)
    path=raw/f'{arm}-{seed}'
    start=time.time()
    found=False
    begin=0
    if resume:
        fn=path.with_suffix('.csv')
        lines=fn.read_text().splitlines()
        length=len(lines)-1
        if length==ticks:return
        candidates=[int(p.stem.split('-')[-1]) for p in raw.glob(f'{path.name}-*.pkl')]
        begin=max(t for t in candidates if t<=length)
        with open(f'{path}-{begin}.pkl','rb') as f:snap,state,rng,found=pickle.load(f)
        w.close();w=World.from_snapshot(snap);b=w.beings['guest']
        assert w.tick==begin
        wrapper.restore(state)
        captured=lines[1:begin+1]
        prefix=lines[begin+1:]
    with path.with_suffix('.csv').open('w') as f:
        o=csv.writer(f,lineterminator='\n')
        o.writerow('t,sleep,use,bend,held,energy,afterE,afterSleep,X,Y,events,food,gain,sig,mask,tie,action,pos,neg,ties,up,down,confirm,G,F,C,L,ns'.split(','))
        if resume:
            for line in captured:f.write(line+'\n')
        for t in range(begin,ticks):
            obs=sense(w,b)
            use=w.use_would(b)[0];bend=w.bend_and_use_would(b)[0]
            held=w.food_in_hand(b)!=None
            ready=not b.sleep and (use in ('eat','pick') or bend in ('eat','pick'))
            if (ready and not found) or t in (0,1000,12000,24000):
                with open(f'{path}-{t}.pkl','wb') as p:pickle.dump((w.snapshot(),wrapper.state(),rng,ready),p)
                found|=ready
            before=b.energy; asleep=b.sleep
            then=time.perf_counter_ns()
            sig=wrapper.number(obs)
            mask,tie,stats=wrapper.engine.decision(obs,sig)
            a=MOVES[stats[0]-1].copy()
            ns=time.perf_counter_ns()-then
            if random:
                then=time.perf_counter_ns()
                rng=advance(rng)
                a=MOVES[rng>>30].copy()
                ns=time.perf_counter_ns()-then
                assert tie==rng>>30
                stats=(tie+1,0,0,4,0,0,0,0,0,0,0)
            ev=w.step({'guest':a})
            meals=[x for x in ev if x['event']=='eat']
            assert len(meals)<=1 and not held
            x,y,_=w.base(b)
            data=[t,asleep,use,bend,int(held),before,b.energy,b.sleep,x,y,' '.join(x['event'] for x in ev),
              meals[0]['detail']['object'] if meals else '',max(0,b.energy-before) if meals else 0,sig,mask,tie,*stats,ns]
            if resume and t<length:
                assert [str(v) if v is not None else '' for v in data[:-1]]==prefix[t-begin].split(',')[:-1]
            o.writerow(data)
            if t%1000==999:
                f.flush();print(arm,seed,t+1,round(time.time()-start,1),flush=True)
    w.close()
if __name__=='__main__':main(sys.argv[1],int(sys.argv[2]),int(sys.argv[3]) if len(sys.argv)>3 else 36000,len(sys.argv)>4)
