"""Precompute every same-predecessor pair before simulating."""
import csv,sys,subprocess,itertools
from pathlib import Path
H=Path(__file__).resolve().parent
sys.path.insert(0,str(H.parent/'032'))
from piano32 import seq,p
keys=sorted(t for t in seq if seq[t])
pairs=[(i,j) for i,j in itertools.combinations(range(1,len(keys)),2) if seq[keys[i-1]]&seq[keys[j-1]]]
offset=min(seq)-1
data=[max(seq)-offset,offset,len(keys)]
for t in keys:
    data.extend([t-offset,len(seq[t])])
    for a,b in sorted(seq[t]):data.extend([p.pitches.index(a),p.pitches.index(b)])
data.extend([len(pairs),*(v for pair in pairs for v in pair),*p.pitches])
subprocess.run(['g++','-O3','-march=native','-std=c++17',str(H/'piano35.cpp'),'-o','/tmp/p35'],check=True)
subprocess.run(['/tmp/p35'],cwd=H,input=' '.join(map(str,data)),text=True,check=True)
