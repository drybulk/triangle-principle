"""Single-effect knockouts along the actual trajectory; no altered score."""
from reference26 import SONGS,play,step,previous
from pathlib import Path
import csv

def run():
    frames=[obs for t,_,obs in play(SONGS[10],8)]
    def follow(skip=0):
        a,f={},set()
        path=[];seen={};acts={}
        for i in range(11000):
            if i>=len(frames):
                key=frozenset(a.items()),frozenset(f)
                if key in seen:
                    c=path[seen[key]:]
                    return acts,c,previous.period([w for g,h,w in c])
                seen[key]=len(path)
            obs=frames[i] if i<len(frames) else ()
            g,h,w=step(a,f,obs,6,3,'active','ignite')
            extra=h-set(obs)-{(u,v) for u,b,v in w}
            if extra:acts[i+1]=sorted(extra)
            if i>=len(frames):path.append((frozenset(a),frozenset(f),frozenset(w)))
            if i+1==skip:g,h,_=previous.step(a,f,obs,6,3,'active','base')
            a,f=g,h
        raise RuntimeError(skip)
    acts,c,p=follow()
    assert p==3 and max(acts)==877
    for t,extra in acts.items():
        _,d,period=follow(t)
        yield t,'|'.join(a+'>'+b for a,b in extra),period,min(len(g) for g,f,w in d),max(len(g) for g,f,w in d),int(set(c)==set(d))

if __name__=='__main__':
    with Path(__file__).with_suffix('.csv').open('w',newline='') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow('tick cancelled W gmin gmax same_orbit'.split())
        w.writerows(run())
