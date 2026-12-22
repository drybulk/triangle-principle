"""Replay split XOR, compare conditional target-time permutations, never update from shuffled targets."""
import csv
import sys
from collections import deque,defaultdict,Counter
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play

def replay(song):
    h=[deque([set()]*8,maxlen=8) for j in range(4)]
    recent=deque(maxlen=8)
    past=Counter()
    src=Counter();dst=Counter()
    rows=[]
    for tick,r,truth in play(song):
        obs=Counter()
        if r:
            for i,(a,b) in enumerate(zip(*song['seq'][r-2:r])):
                if a!=b and 'rest' not in (a,b):obs[a,b]|=1<<i
        assert truth==set(obs)
        G=Counter()
        for i,q in enumerate(h):
            g=set.union(*q)
            f=q[-1]
            out=defaultdict(list)
            for a,b in g:
                G[a,b]|=1<<i
                out[a].append(b)
            q.append({(a,c) for a,b in g for c in out.get(b,()) if a!=c and
                       (((a,b) in f)!=((b,c) in f))}|{e for e,m in obs.items() if m&(1<<i)})
        if obs:
            copy=set().union(*recent)
            cand={e:m for e,m in G.items() if e not in copy}
            rows.append((obs,cand,copy,past.copy(),src.copy(),dst.copy()))
        recent.append(truth)
        for e,m in obs.items():
            past[e]|=m
            src[e[0]]|=m
            dst[e[1]]|=m
    return rows

def measure(song):
    rows=replay(song)
    n=len(rows)
    groups=defaultdict(list)
    total=Counter()
    for i,(obs,cand,copy,past,src,dst) in enumerate(rows):
        total['candidates']+=len(cand)
        for e,m in obs.items():
            if cand.get(e,0)&m: total['same']+=1
            elif e in cand:
                total['other']+=1
                total['seen_source' if cand[e]&past[e] else 'seen_else' if past[e] else 'unseen']+=1
            groups[e[0],m].append(i)
    for model in ('global','quarter','move','move_quarter','move_eligible','move_quarter_eligible','move_eligible_other','move_quarter_eligible_other','move_eligible_range_other','move_quarter_eligible_range_other'):
        z=Counter()
        for i,(obs,cand,copy,past,src,dst) in enumerate(rows):
            for e,m in obs.items():
                if "eligible" in model and e in copy:continue
                if model.endswith('_other') and cand.get(e,0)&m:continue
                if "range" in model and not (src[e[0]]&dst[e[1]]&~m):continue
                pool=groups[e[0],m] if 'move' in model else range(n)
                counts=Counter()
                for j in pool:
                    if 'quarter' in model and 4*i//n!=4*j//n:continue
                    if 'eligible' in model and e in rows[j][2]:continue
                    if "range" in model and not (rows[j][4][e[0]]&rows[j][5][e[1]]&~m):continue
                    v=rows[j][1].get(e,0)
                    if model.endswith('_other') and v&m:continue
                    counts['same' if v&m else 'other' if v else 'miss']+=1
                d=sum(counts.values())
                if not d:
                    assert e not in cand
                    continue
                for c in ['same','other']:
                    z[c+'_expected']+=counts[c]/d
                    if 0<counts[c]<d:
                        z[c+'_vary']+=1
                        z[c+'_vary_expected']+=counts[c]/d
                        if c=='same' and cand.get(e,0)&m or c=='other' and e in cand and not cand[e]&m:
                            z[c+'_vary_hit']+=1
        yield dict(song=song['id'],model=model,**{k:total[k] for k in
            ('candidates','same','other','seen_source','seen_else','unseen')},
            **{c+'_'+k:z[c+'_'+k] for c in ['same','other'] for k in ('expected','vary','vary_hit','vary_expected')})
if __name__=='__main__':
    rows=[r for s in SONGS for r in measure(s)]
    with open('other.csv','w') as fp:
        w=csv.DictWriter(fp,fieldnames=rows[0],lineterminator='\n')
        w.writeheader();w.writerows(rows)
    for model in dict.fromkeys(r['model'] for r in rows):
        group=[r for r in rows if r['model']==model]
        a={k:sum(r[k] for r in group) for k in rows[0] if k not in ('model','song')}
        assert (a['candidates'],a['same'],a['other'])==(759610,5228,917)
        print(model,a,a['other']/a['other_expected'],sum(r['other']>r['other_expected']+1e-8 for r in group),sum(r['other']<r['other_expected']-1e-8 for r in group))
