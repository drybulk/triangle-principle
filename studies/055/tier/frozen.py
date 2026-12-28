"""Single observation substitutions at archived states. No world rollout."""
import ctypes as ct, csv, json, pickle
from pathlib import Path
import mind55 as new
from examples.track1_wrapper import Track1Mind
raw=Path('../../054/tier/raw')
old=ct.CDLL(str(raw.resolve().parent/'graph.so'))
old.decide.argtypes=new.lib.decide.argtypes
old.decide.restype=None

def pulse(n,prior):
    return sum(1<<(31+2*i+((prior>>i)&1)) for i in range(4) if (n^prior)>>i&1)

def run(arm,seed,group):
    begin=min(group)
    base=raw/f'{arm}-{seed}'
    with open(f'{base}-{begin}.pkl','rb') as f: state=pickle.load(f)[1]
    m=Track1Mind(new.Engine(arm));m.restore(state)
    g=m.engine.graph
    with open(f'{base}.csv') as f:
        for r in csv.DictReader(f):
            t=int(r['t'])
            if t<begin: continue
            if t>max(group): break
            x,tie=int(r['mask']),int(r['tie'])
            if t in group:
                row=group[t]
                for removal in ('removed','target_visible','others_visible'):
                    dif=[0]*4
                    for prior in range(13):
                        def branch(key):
                            h=ct.create_string_buffer(g.raw,2880)
                            y=(x&((1<<31)-1))|pulse(int(row[key]),prior)
                            z=new.graph_step(h,arm.encode(),y,tie)
                            return y,h.raw,z[1:3],z[0]
                        for j,(a,b) in enumerate(zip(branch('visible'),branch(removal))):dif[j]+=a!=b
                    yield [arm,seed,t,removal,*dif]
            z=(ct.c_int*11)()
            old.decide(g,arm.encode(),x,tie,0,z)
            assert list(z)==list(map(int,list(r.values())[16:27]))

with open('../vision/audit.csv') as f: records=list(csv.DictReader(f))
with open('frozen.csv','w') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow('arm seed t removal input state votes action'.split())
    for a,s in sorted({(r['arm'],r['seed']) for r in records}):
        w.writerows(run(a,s,{int(r['t']):r for r in records if (r['arm'],r['seed'])==(a,s)}))
