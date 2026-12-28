"""First 1000 physical ticks per seed, no scoring. Compare complete fixed states."""
import csv, json
from madang.world import World
from madang.senses import sense_body,sense_hearing,sense_objects
from mind56 import Engine,Track1Mind,SENSES,MOVES,ct,graph_step

class Obs(dict):
    away=0

def test(seed):
    w=World(seed=seed)
    b=w.add_being('guest',senses=SENSES)
    arms=['pin','cueConfirm','missConfirm','absentConfirm']
    minds=[Track1Mind(Engine(a)) for a in arms]
    disabled={(j,k):ct.create_string_buffer(2880) for j in (2,3) for k in (1,2)}
    counts=[[0]*4 for _ in arms]
    try:
        for t in range(1000):
            obj,mask=sense_objects(w,b)
            obs=Obs(body=sense_body(w,b),hearing=[sense_hearing(w,b)],objects=obj,objects_mask=mask)
            obs.elapsed=1 if t else None
            rs=[]
            for j,m in enumerate(minds):
                x,tie,r=m.engine.decision(obs,m.number(obs))
                assert len(m.engine.state())==2949 and len(m.state())==3130
                rs.append(r)
                for k,v in enumerate((*r[4:7],not(r[4] or r[5]))):counts[j][k]+=v
                assert r[0]==tie+1 and x&96==0
                if j>=2:
                    for mode in (1,2):
                        buf=disabled[j,mode]
                        z=graph_step(buf,m.engine.arm,x,tie,mode)
                        assert z==rs[mode-1] and buf.raw==minds[mode-1].engine.graph.raw
            w.step({'guest':MOVES[tie].copy()})
        for arm,row in zip(arms,counts):yield [seed,arm,1000,*row]
    finally:w.close()

if __name__=='__main__':
    with open('guard.csv','w') as f:
        o=csv.writer(f,lineterminator='\n')
        o.writerow('seed arm ticks promotions demotions confirmed inactive'.split())
        for seed in (3,4,5):o.writerows(test(seed))
