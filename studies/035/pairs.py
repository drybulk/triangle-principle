from pathlib import Path
import sys,csv,itertools
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'034'))
from run import SONGS,play,names
def scenes(s):
    seq=[frozenset()]+[frozenset(o) for _,_,o in play(s)]
    ev=[i for i,o in enumerate(seq) if o]
    rows=[]
    for (p,t),(q,u) in itertools.combinations(zip(ev,ev[1:]),2):
        if not seq[p]&seq[q]:continue
        hist=lambda j:tuple(seq[j-k] if j>=k else frozenset() for k in range(1,9))
        rows.append((s['id'],t,u,int(seq[t]==seq[u]),int(seq[p]==seq[q]),int(hist(t)==hist(u)),int(u-t>8)))
    return rows
if __name__=='__main__':
    rows=[r for s in SONGS for r in scenes(s)]
    with open('pairs.csv','w') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow('song t u same exact recent far'.split());w.writerows(rows)
    print(len(rows),[sum(r[k] for r in rows) for k in range(3,7)])
