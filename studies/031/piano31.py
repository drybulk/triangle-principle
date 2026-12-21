"""Compile the integer tick replay and fork Study 30 at tick 1450."""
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
    exe=Path(td)/'piano31'
    subprocess.run(['g++','-std=c++17','-O3','piano31.cpp','-o',exe],cwd=HERE,check=True)
    subprocess.run([exe],input='\n'.join(data)+'\n',text=True,cwd=HERE,check=True)
