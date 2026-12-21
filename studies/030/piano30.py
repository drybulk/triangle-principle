"""Compile the integer tick replay and verify Study 29's event-preserving baseline."""
from pathlib import Path
from importlib import import_module
import csv,subprocess,sys,tempfile
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]))
p=import_module('studies.029.piano')
assert len(p.pitches)==39
idx={pitch:j for j,pitch in enumerate(p.pitches)}
data=[str(max(p.seq)+3*p.HZ),' '.join(map(str,p.pitches))]
data.extend(f'{t} {idx[a]*39+idx[b]}' for t,edges in p.seq.items() for a,b in sorted(edges))
with tempfile.TemporaryDirectory() as td:
    exe=Path(td)/'piano30'
    subprocess.run(['g++','-std=c++17','-O3','piano30.cpp','-o',exe],cwd=HERE,check=True)
    subprocess.run([exe],input='\n'.join(data)+'\n',text=True,cwd=HERE,check=True)
with open(HERE.parent/'029/piano.csv') as f:
    old=next(r for r in csv.DictReader(f) if r['mode']=='all')
with open(HERE/'piano30.csv') as f:
    flat,*rest=csv.DictReader(f)
for x,y in zip('births birth_ticks triangles max_g end_g end_f'.split(),'births times triangles max_g g_end f_end'.split()):
    assert flat[x]==old[y],(x,flat[x],old[y])
for r in [flat,*rest]:
    assert int(r['scheduled'])==int(r['due'])+int(r['end_queue'])
