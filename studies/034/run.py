from pathlib import Path
import sys,subprocess
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play
names=['*']+sorted(set(x for s in SONGS for row in s['seq'] for x in row)-{'rest'})
assert len(names)==64
if __name__=='__main__':
    data=[]
    for s in SONGS:
        seq=list(play(s))
        data.append(len(seq))
        for _,_,o in seq:
            data.append(len(o))
            for a,b in sorted(o):data.extend((names.index(a),names.index(b)))
    subprocess.run('g++ -std=c++17 -O3 -march=native engine.cpp -o /tmp/engine34'.split(),check=True)
    subprocess.run(['/tmp/engine34'],input=' '.join(map(str,data)),text=True,check=True)
    subprocess.run('g++ -std=c++17 -O3 -march=native control.cpp -o /tmp/control34'.split(),check=True)
    subprocess.run(['/tmp/control34'],input=' '.join(map(str,data)),text=True,check=True)
