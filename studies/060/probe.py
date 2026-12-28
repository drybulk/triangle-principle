"""Intervene only in cloned worlds. Cache physical outcomes per action and scene."""
from live import *
import mind60, importlib.util
spec=importlib.util.spec_from_file_location('food','../054/tier/food.py')
food=importlib.util.module_from_spec(spec);spec.loader.exec_module(food)
def choose(state,arm,obs,a=None):
    m=getattr(mind60,arm)()
    m.restore(state)
    prev=m.engine.graph.raw
    mask,tie,z=m.engine.decision(obs,m.number(obs))
    if a is not None:
        m.engine.graph.raw=prev
        graph_step(m.engine.graph,m.engine.arm,mask,tie,m.engine.mode,a)
    return m,mask,tie,z
def pivot_without(mask,tie,choice):
    p,q=choice[1]&~mask,choice[2]
    opts=[(tie+j)%4 for j in range(4)]
    return max(opts,key=lambda k:((p>>k)&1)-((q>>k)&1))+1
def run(fn):
    idx,seed,t=map(int,fn.stem.split('-'))
    with fn.open('rb') as f:snap,states=pickle.load(f)
    records=[]
    for remove in (0,1):
        w=World.from_snapshot(snap)
        try:
            b=w.beings['guest']
            if remove:food._empty(w,b,False)
            obs=sense(w,b)
            possible=('eat','pick')
            ready=not b.sleep and (w.use_would(b)[0] in possible or w.bend_and_use_would(b)[0] in possible)
            assert ready!=bool(remove)
            future={}
            for a in range(5):
                q=w.fork()
                try:
                    ev=q.step({'guest':MOVES[a-1].copy() if a else {}})
                    meal=sum(e['event']=='eat' for e in ev)
                    future[a]=meal,sense(q,q.beings['guest'])
                finally:q.close()
            for name,state in states.items():
                m,mask,tie,z=choose(state,name,obs)
                a=z[0]
                r=dict(seed=seed,t=t,group=idx,arm=name,remove=remove,objects=int(sum(obs['objects_mask'])),
                       mask=mask,tie=tie+1,action=a,pos=z[1],neg=z[2],ties=z[3],c45=z[16],f45=z[17],g45=z[18],
                       without45=pivot_without(8,tie,z),eat=future[a][0])
                for j,(meal,nxt) in future.items():
                    e=choose(state,name,obs,j)[0]
                    s=e.number(nxt)
                    _,_,post=e.engine.decision(nxt,s)
                    r.update({f'eat{j}':meal,f'sig{j}':s,f'credit{j}':post[11]})
                records.append(r)
        finally:w.close()
    return records
def save(name,records):
    with open(name,'w') as f:
        w=csv.DictWriter(f,list(records[0]),lineterminator='\n')
        w.writeheader();w.writerows(records)
if __name__=='__main__':
    for fn in sorted(Path('raw').glob('*.pkl')):
        p=Path('tmp')/(fn.stem+'.pairs')
        if not p.exists():save(p,run(fn))
    records=[]
    for fn in sorted(Path('raw').glob('*.pkl')):
        with open(Path('tmp')/(fn.stem+'.pairs')) as f:records.extend(csv.DictReader(f))
    if records:save('causal_probe.csv',records)
