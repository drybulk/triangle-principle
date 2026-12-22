from pathlib import Path
import sys,subprocess,csv
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play

def trials():
    for s in SONGS:
        seq={t:o for t,_,o in play(s)}
        t0=next(t for t in seq if seq[t])
        names=['*']+sorted(set(sum(s['seq'],[]))-{'rest'})
        for x in sorted(set.union(*(set(e) for e in seq[t0]))):
            yield s['id'],x,t0,seq,names
if __name__=='__main__':
    subprocess.run('g++ -O3 -std=c++17 scan.cpp -o /tmp/scan33'.split(),check=True)
    data=[]
    for i,x,t,seq,n in trials():
        data.extend([i,len(n),n.index(x),t,len(seq),*n])
        for obs in seq.values():
            data.append(len(obs))
            for a,b in sorted(obs):data.extend([n.index(a),n.index(b)])
    subprocess.run(['/tmp/scan33'],input=' '.join(map(str,data)),text=True,check=True)
