from mind60 import *
from madang.world import World
from madang.senses import sense_body,sense_hearing,sense_objects
import sys,time,csv,pickle
class Obs(dict):away=0
def sense(w,b):
    objs,mask=sense_objects(w,b)
    o=Obs(body=sense_body(w,b),hearing=[sense_hearing(w,b)],objects=objs,objects_mask=mask)
    o.elapsed=1 if w.tick else None
    return o
def main(key,seed,ticks):
    w=World(seed=seed);b=w.add_being('guest',senses=SENSES)
    arms=['M'+str(m)+a+sig for m in (0,5,6,7) for a in ('missConfirm','absentConfirm') for sig in ('ON','OFF') if m!=7 or sig=='ON']
    minds={a:globals()[a]() for a in arms}
    files={a:open(f'raw/{a}-{seed}.csv','w') for a in arms}
    writers={a:csv.writer(f,lineterminator='\n') for a,f in files.items()}
    for o in writers.values():o.writerow('t,sleep,use,bend,held,energy,afterE,afterSleep,X,Y,events,food,gain,sig,mask,tie,action,pos,neg,ties,up,down,confirm,G,F,C,L,prom,dem,Gpre,Fpre,F04,C45,F45,G45,noC,old,ns'.split(','))
    start=time.time()
    groups=[(w,arms)]
    for t in range(ticks):
      nxt=[]
      for idx,(w,keys) in enumerate(groups):
        assert w.tick==t
        b=w.beings['guest']
        obs=sense(w,b);before=b.energy;sl=b.sleep
        u=w.use_would(b)[0];v=w.bend_and_use_would(b)[0];held=w.food_in_hand(b)!=None
        if not sl and (u in ('eat','pick') or v in ('eat','pick')):
            with open(f'raw/{idx}-{seed}-{t}.pkl','wb') as f:pickle.dump((w.snapshot(),{a:m.state() for a in keys for m in [minds[a]]}),f)
        rec={}
        for a in keys:
            m=minds[a]
            then=time.perf_counter_ns();sig=m.number(obs);mask,tie,z=m.engine.decision(obs,sig);ns=time.perf_counter_ns()-then
            rec[a]=(sig,mask,tie,*z,ns)
            if a.endswith('OFF'):assert not sig and z[3]==4 and z[0]==tie+1
            if t in (0,ticks-1):assert len(m.engine.state())==2949 and len(m.state())==3130
        by={}
        for a,q in rec.items():by.setdefault(q[3],[]).append(a)
        forks=[w]+[w.fork() for _ in range(len(by)-1)]
        for sim,(move,subset) in zip(forks,by.items()):
            b=sim.beings['guest']
            ev=sim.step({'guest':MOVES[move-1].copy()})
            meals=[e for e in ev if e['event']=='eat']
            x,y,_=sim.base(b)
            prefix=[t,sl,u,v,int(held),before,b.energy,b.sleep,x,y,' '.join(e['event'] for e in ev),meals[0]['detail']['object'] if meals else '',max(0,b.energy-before) if meals else 0]
            for a in subset:writers[a].writerow((*prefix,*rec[a]))
            nxt.append((sim,subset))
      groups=nxt
      if t%1000==999:
        for f in files.values():f.flush()
        print(seed,t+1,len(groups),round(time.time()-start,1),flush=True)
    for w,_ in groups:w.close()
    for f in files.values():f.close()
if __name__=='__main__':main('all',int(sys.argv[1]),36000)
