import sys,csv,pickle
from pathlib import Path
from concurrent.futures import ProcessPoolExecutor
import mujoco
from madang.keeping import STATE_SIG
import numpy as np
from features import bits4,count4,ray4
tier=Path(__file__).resolve().parents[2]/'054/tier'
sys.path.insert(0,str(tier))
import mind54
from live import sense,World,Track1Mind
from food import _empty
from madang.senses import sense_objects,sense_skin
def read(p):
    with p.open() as f:return list(csv.DictReader(f))
def scan(w,b):
    obs=sense(w,b)
    obs['objects'],obs['objects_mask']=sense_objects(w,b)
    obs['skin']=sense_skin(w,b)
    return obs

def split_scene(w,b,target,only):
    """Remove only the selected target, or remove its complement. Evaluator only."""
    assert w.edition == 2 and b.hold is None
    items = [('eat',i) for i,obj in enumerate(w.scene.objects) if obj.edible and i not in w.parked]
    items += [('pick',int(i)) for i in np.flatnonzero(w.nature.face.mushrooms)]
    assert target in items
    selected = [key for key in items if (key == target) == only]
    for kind,i in selected:
        if kind == 'pick':
            w.nature.pick(i)
    def edit():
        for kind,i in selected:
            if kind == 'eat':
                w._park(i)
    edit()
    current = w._physics_state()
    mujoco.mj_setState(w.model,w.data,w._seen,STATE_SIG)
    edit()
    w._forward()
    mujoco.mj_setState(w.model,w.data,current,STATE_SIG)


def pulse(bits,previous):
    return tuple(v-u for v,u in zip(bits,previous))


def compare(w,b,p,sig,original):
    target=w.bend_and_use_would(b)
    details=dict(kind=target[0])
    for mode in ('target','others','sham'):
        h=w.fork()
        try:
            g=h.beings['guest']
            assert h.bend_and_use_would(g)==target
            if mode!='sham':
                split_scene(h,g,target,mode=='target')
            after=h.bend_and_use_would(g)
            assert (after==target)==(mode!='target')
            q=scan(h,g)
            if mode=='sham':
                for key in p:
                    assert np.array_equal(p[key],q[key]),key
                continue
            details.update({mode+'_'+k:v for k,v in dict(
                bend_possible=int(after[0] in ('eat','pick')),
                visible=int(q['objects_mask'].sum()),
                mask_count4=int(count4(p)!=count4(q)),
                bits=sum(u!=v for u,v in zip(count4(p),count4(q))),
                objects=int(not np.array_equal(p['objects'],q['objects'])),
                rays=int(not np.array_equal(p['rays'],q['rays'])),
                mask_ray4=int(ray4(p)!=ray4(q)),
                mask54=int(original!=sig(q))).items()})
        finally:
            h.close()
    return details


def audit(path):
    arm,seed=path.stem.split('-')
    data=read(path)
    ref={int(r['t']):r for r in read(tier/'opportunities.csv') if r['arm']==arm and r['seed']==seed}
    first=min(ref)
    with (tier/f'raw/{path.stem}-{first}.pkl').open('rb') as f:snap,state,_,ready=pickle.load(f)
    assert ready
    w=World.from_snapshot(snap);b=w.beings['guest']
    m=Track1Mind(mind54.Engine(arm));m.restore(state)
    out=[]
    try:
        for t in range(first,max(ref)+1):
            r=data[t];obs=sense(w,b)
            if t in ref:
                p=scan(w,b)
                h=w.fork()
                try:
                    g=h.beings['guest']
                    _empty(h,g,False)
                    q=scan(h,g)
                    assert w.bend_and_use_would(b)[0] in ('eat','pick')
                    assert h.bend_and_use_would(g)[0] not in ('eat','pick')
                    assert h.use_would(g)[0] not in ('eat','pick')
                finally:h.close()
                changed=np.any(p['rays']!=q['rays'],axis=1)
                assert int(changed.sum())==int(ref[t]['rays_changed'])
                def sig(x):
                    temp=Track1Mind(mind54.Engine(arm));temp.restore(m.state())
                    val=temp.number(x)
                    return temp.engine.decision(x,val)[0]
                original=sig(p)
                assert original==int(r['mask'])==sig(q)
                n=int(p['objects_mask'].sum());k=int(q['objects_mask'].sum())
                values=dict(arm=arm,seed=seed,t=t,body=int(not np.array_equal(p['body'],q['body'])),
                   touch=int(not np.array_equal(p['body'][7:11],q['body'][7:11])),
                   posture=int(not np.array_equal(p['body'][:7],q['body'][:7])),
                   energy=int(not np.array_equal(p['body'][11:],q['body'][11:])),
                   hearing=int(p['hearing']!=q['hearing']),skin=int(not np.array_equal(p['skin'],q['skin'])),
                   rays=int(changed.any()),low=int(changed[:11].any()),distance=int(np.any(p['rays'][:,0]!=q['rays'][:,0])),
                   rgb=int(np.any(p['rays'][:,1:]!=q['rays'][:,1:])),ray_index='+'.join(map(str,np.where(changed)[0])),
                   mask54=int(original!=sig(q)),objects=int(not np.array_equal(p['objects'],q['objects'])),
                   visible=n,removed=k,mask_count4=int(count4(p)!=count4(q)),mask_ray4=int(ray4(p)!=ray4(q)))
                values.update(bits=sum(u!=v for u,v in zip(count4(p),count4(q))))
                values.update(compare(w,b,p,sig,original))
                out.append(values)
            act=m.act(obs)
            assert act==mind54.MOVES[int(r['action'])-1]
            w.step({'guest':act})
            assert b.energy==float(r['afterE'])
    finally:w.close()
    return out
if __name__=='__main__':
    for previous in map(bits4,range(16)):
        assert len({pulse(bits4(x),previous) for x in range(13)})==13
    paths=sorted(p for p in (tier/'raw').glob('*-?.csv') if 'random' not in p.name)
    assert len(paths)==12
    with ProcessPoolExecutor(5) as pool:
        records=[r for block in pool.map(audit,paths) for r in block]
    assert len(records)==44
    with open('audit.csv','w') as f:
        w=csv.DictWriter(f,fieldnames=records[0].keys(),lineterminator='\n');w.writeheader();w.writerows(records)
    print({k:sum(r[k] for r in records) for k in records[0] if isinstance(records[0][k],int)})
