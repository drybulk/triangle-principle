"""Study 31. One shot intervention at the joint birth in song 38."""
from pathlib import Path
from importlib import import_module
from itertools import combinations
from math import lcm
import sys, csv

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]))
old = import_module('studies.030.case38')
period = old.ref.previous.period
x,z = old.TARGET
u,v = old.VIA
def links(y):
    return {((x,y),(x,z)),((y,z),(x,z))}
L, R = links(u), links(v)
bridge = {(x,(x,y)) for y in (u,v)} | {(y,(y,z)) for y in (u,v)} | {((x,z),z)}
modes = dict(flat=set(), isolated=L|R, bridge=bridge, AA=bridge|L, FF=bridge|R, both=bridge|L|R)

def planar(edges):
    return {e for e in edges if all(isinstance(a,str) for a in e)}

def run(start,extra,frozen=False,suppress=True):
    g = start[0]|dict.fromkeys(extra,5)
    f = start[1]|extra
    states=[]
    seen={}
    while len(states)<10000:
        key = frozenset(g.items()),frozenset(f)
        if key in seen:
            return states,seen[key]
        seen[key]=len(states)
        d,h,w=old.old(g,f) if suppress else old.ref.previous.step(g,f,(),5,3,'active','base')
        if frozen:
            d = dict.fromkeys(g.keys()|h,5)
        used={e for a,b,c in w for e in ((a,b),(b,c))}
        base=planar(w)
        mix={q for q in w if any(isinstance(n,str) for n in q)}-base
        states.append(dict(W=base, mixed=mix, upper=w-base-mix, all_W=w,
                           new=planar(d.keys()-g.keys()), new_all=d.keys()-g.keys(),
                           G=planar(d), F=planar(h), due=planar(f), due_read=planar(f&used),
                           used=planar(used), used_all=used, due_all=f, age=g,
                           G_all=set(d), F_all=h))
        g,f=d,h
    raise RuntimeError("No recurrence by 10,000 ticks")

def frame(run, i):
    data,j=run
    return data[i if i<j else j+(i-j)%(len(data)-j)]

def first(a,b,k):
    j=max(a[1],b[1])
    p=lcm(*(len(x[0])-x[1] for x in [a,b]))
    return next((158+i for i in range(j+p) if frame(a,i)[k]!=frame(b,i)[k]),None)

def write(path,rows):
    with open(HERE/path,'w') as f:
        out=csv.DictWriter(f,fieldnames=list(rows[0]),lineterminator='\n')
        out.writeheader()
        out.writerows(rows)

def stats(m,trace,frozen,suppress):
    data,i=trace
    cycle=data[i:]
    row=dict(mode=m,frozen=int(frozen),suppress=int(suppress),cycle_at=158+i,span=len(cycle))
    for k in ('all_W','W','used','mixed','F','G'):
        row['p_'+k]=period([a[k] for a in cycle])
    for k in ('G','F','W','mixed','new','new_all'):
        row['cycle_'+k]=sum(len(a[k]) for a in cycle)
    for k in ('F_all','F','G','G_all'):
        row['empty_'+k]=next((158+j for j,a in enumerate(data) if not a[k]),None)
    for k in ('due','due_read','W','mixed','new','new_all'):
        row['n32_'+k]=sum(len(frame(trace,j)[k]) for j in range(32))
    row['n32_intermediate_returns']=sum(sum(1 for a,b,c in frame(trace,j)['mixed']
                     if isinstance(a,str) and isinstance(c,str)) for j in range(32))
    return row

def changes(a,b):
    return {k:first(a,b,k) for k in ('mixed','W','used','F','G','new')}

def main():
    start=old.initial()
    totals=[];pairs=[];cuts=[]
    for suppress in (True,False):
        for frozen in (False,True):
            runs={m:run(start,extra,frozen,suppress) for m,extra in modes.items()}
            for m,trace in runs.items():
                totals.append(stats(m,trace,frozen,suppress))
            for a,b in combinations(modes,2):
                delta=changes(runs[a],runs[b])
                pairs.append(dict(suppress=int(suppress),frozen=int(frozen),left=a,right=b,**delta))
                if (a,b) in [('flat','isolated'),('AA','FF')]:
                    assert all(t is None for k,t in delta.items() if k!='mixed')
            if not frozen:
                assert first(runs['bridge'],runs['AA'],'F')==(160 if suppress else 161)
                assert first(runs['bridge'],runs['AA'],'W')==(161 if suppress else 162)
                if suppress:
                    assert stats('flat',runs['flat'],False,True)['p_W']==6
                    assert not frame(runs['bridge'],30)['G_all']
                    assert stats('both',runs['both'],False,True)['p_W']==1
                    assert all(not frame(runs['both'],j)['W'] for j in (12,13))
                    assert len(frame(runs['bridge'],2)['F']-frame(runs['AA'],2)['F'])==8
        order=[(x,(x,u)),(x,(x,v)),(u,(u,z)),(v,(v,z)),((x,z),z)]
        for bits in range(32):
            subset={e for j,e in enumerate(order) if bits & 1<<j}
            a,b=[run(start,subset|extra,False,suppress) for extra in (L,R)]
            d=changes(a,b)
            cuts.append(dict(suppress=int(suppress),mask=bits,**d))
            if bits==21 and not suppress:
                assert [d[k] for k in ('mixed','F','W','G')]==[159,161,162,170]
                e=('F',z)
                assert {t for t in frame(a,3)['all_W'] if (t[0],t[2])==e}=={('F',(x,u),z)}
                assert e not in frame(b,3)['F']
                for link in L:
                    q=run(start,subset|{link},False,False)
                    assert (e in frame(q,3)['F'])==(link[0]==(x,u))
            if bits in (4,8):
                if suppress:
                    assert [d[k] for k in ('mixed','F','W','G')]==[159,160,161,164]
                    assert len(frame(a,2)['F']^frame(b,2)['F'])==3
                else:
                    assert not d['W'] and not d['F'] and not d['G']
    for s,expected in [(1,[31,22,22,16,8]),(0,[31,12,12,6,0])]:
        assert [sum(bool(r[k]) for r in cuts if r['suppress']==s) for k in ('mixed','W','F','G','new')]==expected
    write('case38.csv',totals)
    write('case38_pairs.csv',pairs)
    write('case38_cuts.csv',cuts)
    for s in (1,0):
        print('suppress',s, {k:sum(bool(r[k]) for r in cuts if r['suppress']==s)
                              for k in ('mixed','W','F','G','new')})
if __name__=='__main__':main()
