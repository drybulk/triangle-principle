from pathlib import Path
from importlib import import_module
import csv,sys,subprocess
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]))
r=import_module('studies.028.run')
data=''.join(r.packet(*r.bach(i),i,5 if i==19 else 3,s,512 if i==19 else 28000)
             for i in [19,1,38] for s in [1,2,3])
with open(here/'results.csv','w') as f:
    print('song,seed,mode,horizon,g,f,peak_g,births,multi_births,last128,last_birth,death,w,blocked,active,read,active_never_read,due_unused,peak_q,peak_faces,peak_unique,entry,span,wt,shift,cycle_births,freeze',file=f,flush=True)
    subprocess.run(['/tmp/e30'],input=data,text=True,stdout=f,check=True)
rows=list(csv.DictReader(open(here/'results.csv')))
assert len(rows)==27
assert [r.closure(set.union(*r.bach(i)[1].values())) for i in (1,38)]==[420,600]
for d in rows:
    if d['mode']=='0' and d['song']!='38':
        old,=[x for x in csv.DictReader(open(here.parent/'029/results.csv')) if x['clock']=='local' and x['policy']=='2' and x['pre']=='0' and x['song']==d['song'] and x['seed']==d['seed']]
        for j in 'g f births last128 wt shift'.split():assert old[j]==d[j],(j,old[j],d[j])
        assert old['triangles']==d['w']
