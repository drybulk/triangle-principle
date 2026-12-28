import sys,random,csv,time,inspect
from pathlib import Path
from madang.world import World
from madang.senses import sense_body,sense_hearing
from examples.track1_wrapper import body_signal
from tri52 import Probe,motor
assert inspect.signature(body_signal).parameters['low'].default is None
class Obs(dict):elapsed=1
arm,seed=sys.argv[1],int(sys.argv[2])
rng=random.Random(53000+seed)
w=World(seed=seed)
b=w.add_being('guest',senses=('body','hearing'))
m=Probe(); m.policy=arm.encode()
def sensory():return Obs(body=sense_body(w,b),hearing=[sense_hearing(w,b)])
obs=sensory()
Path('raw').mkdir(exist_ok=True)
with open(f'raw/{arm}-{seed}.csv','w') as f:
 o=csv.writer(f,lineterminator='\n')
 o.writerow('t,x,y,z,energy,fatigue,sleep,held,use,bend,speed,hearing,move,turn,useKey,bendKey,drop,up,G,F,C,I,L,confirm,afterE,afterT,afterSleep,X,Y,Z,signal,events'.split(','))
 start=time.time()
 for t in range(36000):
    xyz=list(w.base(b));sl=b.sleep
    held=w.food_in_hand(b)!=None
    use=w.use_would(b)[0]; bend=w.bend_and_use_would(b)[0]
    if arm=='random':
        stats=(0,)*8
        a={'move':[.5,rng.choice([-.5,0,.5])]}
    else:
        stats=m.observe(obs);a=motor(stats)
        assert len(m.state())==2882
    ev=w.step({'guest':a})
    after=sensory()
    sig=body_signal(obs['body'],after['body'],1)
    o.writerow([t,*xyz,*obs['body'][11:13],sl,int(held),use,bend,obs['body'][0],obs['hearing'][0],*a['move'],int(a.get('use',0)),int(a.get('bend',0)),*stats,b.energy,b.fatigue,b.sleep,*w.base(b),sig,' '.join(x.get('event','') for x in ev)])
    obs=after
    if t%1000==999:
        f.flush();print(arm,seed,t+1,round(time.time()-start,1),flush=True)
w.close()
