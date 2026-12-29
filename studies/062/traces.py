"""Observe the frozen 60 learner. All food-dependent masks live in the evaluator."""
import csv, pickle, struct, ctypes as ct
from pathlib import Path
import live, mind60
def read(path):
    with open(path) as f:return list(csv.DictReader(f))
def save(path,rows):
    with open(path,'w') as f:
        w=csv.DictWriter(f,list(rows[0]),lineterminator='\n')
        w.writeheader();w.writerows(rows)
def bit(x,j):return x>>j&1
def state(r,s,y):
    if not bit(r[s],y):return '-'
    return ('O','D','L','C')[bit(r[80+s],y)+2*bit(r[120+s],y)]
def unpack(buf):return struct.unpack('<160Q',buf.raw[:1280])
observe=ct.CDLL('./tmp/traces.so').observe
U=ct.c_uint64
observe.argtypes=[ct.c_void_p,ct.c_char_p,ct.c_int,U,ct.POINTER(U)]
observe.restype=None
def advance(buf,e,beats,mask):
    r=(U*240)()
    observe(buf,e.arm,e.mode,mask,r)
    beats.append((unpack(buf),list(r)))
def process(r):
    arm=r['arm'];seed=int(r['seed']);t=int(r['t'])
    q=[s for s in approaches if s['arm']==arm and int(s['seed'])==seed and int(s['t'])==t-1]
    assert len(q)==4 and q[-1]['act']=='4'
    group=q[0]['group'];fn=raw/f'{group}-{seed}-{t-1}.pkl'
    with fn.open('rb') as f: snap,dest=pickle.load(f)
    pre=[]
    for p in raw.glob(f'pre-{seed}-{t-1}-*.pkl'):
        with p.open('rb') as f: states=pickle.load(f)[1]
        if arm in states:pre.append(states[arm])
    assert len(pre)==1
    m=getattr(mind60,arm)();m.restore(pre[0]);e=m.engine
    buf=ct.create_string_buffer(e.graph.raw,2880)
    beats=[(unpack(buf),None)]
    for j,row in enumerate(q):
        x=int(row['present']);a=int(row['act'])
        if j==3:assert buf.raw==pickle.loads(dest[arm])['engine'][:2880]
        advance(buf,e,beats,x);advance(buf,e,beats,1<<a)
    # Replay actual actions and sensory updates, including beyond the cropped tapes.
    m.restore(dest[arm]);w=live.World.from_snapshot(snap)
    try:
        for h in range(-1,9):
            obs=live.sense(w,w.beings['guest'])
            x,tie,z=e.decision(obs,m.number(obs))
            if h<0:assert x==int(q[-1]['present']) and z[0]==4
            else:
                if h==0:
                    assert x&32 and z[11]==int(r['credit'])
                    arrival=x
                advance(buf,e,beats,x);advance(buf,e,beats,1<<z[0])
            assert e.graph.raw==buf.raw
            ev=w.step({'guest':live.MOVES[z[0]-1].copy()})
            if h<0:assert any(s['event']=='eat' for s in ev)
    finally:w.close()
    masks=[int(s['present']) for s in q]
    gone=[x&~int(s['removed']) for x,s in zip(masks,q)]
    head=dict(arm=arm,seed=seed,t=t,group=group,repeat=int(r['repeat']),credit45=bit(int(r['credit']),3))
    nodes=[]
    for s in range(7,39):
        if not any(bit(x,s) for x in masks+[arrival]):continue
        removed=s>=31 and any(bit(x,s) for x in gone)
        prior=int(any(bit(x,s) for x in masks))
        g=beats[8][0]
        node=dict(**head,s=s,all=prior,object=int(s>=31)*prior,lost=int(removed),actPulse=bit(masks[-1],s),
                  atSignal=bit(arrival,s),arrivalObject=int(s>=31)*bit(arrival,s),
                  left=bit(g[0],s),leftF=bit(g[40],s),right=bit(g[s],5),rightF=bit(g[40+s],5))
        st=lambda j,y:state(beats[j][0],s,y)
        for y in (4,5):
            v=[st(j,y) for j in range(len(beats))]
            for k,j in [('start',0),('decision',7),('pre',8),('post',9),('next',11),('end',25)]:
                node[k+str(y)]=v[j]
            node[f'born{y}']=sum(v[j-1]=='-' and v[j]!='-' for j in range(1,10))
            node[f'up{y}']=sum(bit(b[80+s],y) for _,b in beats[1:10])
            node[f'upLater{y}']=sum(bit(b[80+s],y) for _,b in beats[10:26])
            node[f'keep{y}']=int('-' not in v[9:26])
            node[f'used{y}']=sum(bit(b[s],y) for _,b in beats[1:10])
            node[f'usedLater{y}']=sum(bit(b[s],y) for _,b in beats[10:26])
        node['quietPaths']=beats[9][1][120+s]
        node['quietUp']=beats[9][1][160+s]
        node["quietCredit45"]=beats[9][1][200+s]
        node['via4AtSignal']=bit(beats[9][1][40+s],4)
        node['via4After']=sum(bit(b[40+s],4) for _,b in beats[10:26])
        node['viaSAtSignal']=bit(beats[9][1][40],s)
        nodes.append(node)
    print(arm,t,len(nodes),flush=True)
    return head,nodes
raw=Path('../061/raw')
approaches=read('../061/approach.csv')
data=[process(r) for r in read('../060/signals.csv')]
save('traces.csv',[s for h,n in data for s in n])
summary=[]
for h,n in data:
    for group in ('all','object','lost','arrivalObject'):
        sel=[s for s in n if s[group]]
        k=dict(**h,scope=group,n=len(sel))
        for y in '45':
            for key in ('start','decision','pre','post','next','end'):
                k[key+y]=sum(s[key+y]!='-' for s in sel)
            for key in ('born','up','upLater','keep','used','usedLater'):
                k[key+y]=sum(s[key+y]>0 for s in sel)
            k['postC'+y]=sum(s['post'+y]=='C' for s in sel)
        for key in ('via4AtSignal','via4After','viaSAtSignal'):
            k[key]=sum(s[key]>0 for s in sel)
        k['bothPost']=sum(s['post4']!='-' and s['post5']!='-' for s in sel)
        k['bothC']=sum(s['post4']==s['post5']=='C' for s in sel)
        summary.append(k)
save('traces_summary.csv',summary)
totals=[]
for cohort,keep in [('first',lambda h:not h['repeat']),('repeat',lambda h:h['repeat']),('credit45',lambda h:h['credit45'])]:
    for scope in ('all','object','lost','arrivalObject'):
        rows=[s for s in summary if keep(s) and s['scope']==scope]
        nodes=[s for h,n in data if keep(h) for s in n if s[scope]]
        k=dict(cohort=cohort,scope=scope,events=len(rows),covered=sum(s['n']>0 for s in rows))
        for name in list(rows[0])[7:]:k[name]=sum(s[name] for s in rows)
        for a,b in ((0,0),(0,1),(1,0),(1,1)):
            k[f'w{a}{b}']=sum(s['left'] and s['right'] and (s['leftF'],s['rightF'])==(a,b) for s in nodes)
        assert k['w10']+k['w01']==k['viaSAtSignal']
        totals.append(k)
save('traces_totals.csv',totals)
