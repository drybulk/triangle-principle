"""One-tick intervention while retaining all conclusions, song 18."""
from reference27 import step, SONGS, play, previous, HERE
import csv
from concurrent.futures import ProcessPoolExecutor
frames=[o for t,_,o in play(SONGS[17],8)]+[set()]*4
def tick(a,f,obs,gate='multi'):
    return step(a,f,obs,6,3,'active','ignite',gate)

def baseline():
    age,f={},set()
    for t,obs in enumerate(frames,1):
        a,h,w=tick(age,f,obs)
        raw=set(obs)|{(u,z) for u,b,z in w}
        extra=tick(age,f,obs,'all')[1]-h
        for edit in sorted(extra|(h-raw)):
            group='add_single' if edit in extra else 'omit_multi'
            support=sorted((u,b,z) for u,b,z in w if (b,z)==edit and (u,z) not in age)
            yield t,group,edit,age,f,support
        age,f=a,h

def change(item):
    t,group,edit,age,f,support=item
    a,h,w=tick(age,f,frames[t-1])
    h=h^{edit}
    if edit in h:a[edit]=6
    elif age[edit]==1:a.pop(edit)
    else:a[edit]=age[edit]-1
    for obs in frames[t:]:
        a,h,_=tick(a,h,obs)
    seen,path={},[]
    while True:
        key=frozenset(a.items()),frozenset(h)
        if key in seen:break
        seen[key]=len(path)
        b,y,w=tick(a,h,())
        path.append((len(a),w))
        a,h=b,y
        assert len(path)<10000
    tail=path[seen[key]:]
    return [t,group,'>'.join(edit),'|'.join('>'.join(s) for s in support),min(n for n,w in tail),max(n for n,w in tail),previous.period([w for n,w in tail])]

if __name__=='__main__':
    with ProcessPoolExecutor(4) as pool,(HERE/'song18.csv').open('w',newline='') as out:
        w=csv.writer(out,lineterminator='\n')
        w.writerow('tick edit edge paths gmin gmax wp'.split())
        w.writerows(pool.map(change,baseline()))
