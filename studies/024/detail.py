"""Named-edge period decomposition and interventions in the natural orbit of song 60."""
from reference24 import step, SONGS, play
from collections import defaultdict

def analyze(song,rate,k,r,mode):
    age,f={},set()
    for _,_,obs in play(SONGS[song-1],rate):
        age,f,_=step(age,f,obs,k,r,mode)
    seen={};path=[]
    while (key:=(frozenset(age.items()),frozenset(f))) not in seen:
        seen[key]=len(path)
        a,h,reads=step(age,f,(),k,r,mode)
        path.append((age,f,reads))
        age,f=a,h
    cycle=path[seen[key]:]
    if song==60:
        pair={('A','B'),('B','A')}
        for g,f,reads in cycle:
            print('stored',sorted(g),'active',sorted(f),'read',sorted(reads))
            assert {u for u,v in f}=={'G#'} and pair<=g.keys()
            for block in [*sorted(pair),None]:
                a,h=g,f
                seen=set()
                while (key:=(frozenset(a.items()),frozenset(h))) not in seen:
                    seen.add(key)
                    b,h,_=step(a,h,(),k,r,'both' if block else 'active')
                    if block in a:
                        assert block not in h
                        if a[block]==1: b.pop(block,None)
                        else: b[block]=a[block]-1
                    a=b
                assert not h and not a
            for cut in sorted(g):
                a=dict(g)
                del a[cut]
                h=f-{cut}
                seen=set()
                while (key:=(frozenset(a.items()),frozenset(h))) not in seen:
                    seen.add(key)
                    a,h,_=step(a,h,(),k,r,mode)
                if cut in pair: assert not h and not a
                print('remove',cut,'surviving',len(h))
            a,h=g,set()
            for _ in range(k):
                a,h,_=step(a,h,(),k,r,mode)
            assert not a and not h
    for j in range(3):
        edges=set.union(*(set(row[j]) for row in cycle))
        groups=defaultdict(list)
        for e in sorted(edges):
            seq=[e in row[j] for row in cycle]
            p=next(d for d in range(1,len(seq)+1) if len(seq)%d==0 and seq==seq[:d]*(len(seq)//d))
            groups[p].append(e)
        print(song,k,j,[(p,len(v),v if len(v)<=5 else v[0]) for p,v in sorted(groups.items())])
if __name__=='__main__':
    analyze(60,4,5,5,'both')
    for k in (10,12):analyze(19,8,k,3,'read')
