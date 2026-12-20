"""Deletion-only interventions on the song 60 XOR orbit. No new edges or inputs."""
from reference25 import score_cycle, step, period
from itertools import combinations
from collections import Counter

def orbit(age,f,fb='ignite',immortal=False,k=3):
    seen,path={},[]
    while True:
        key=(frozenset(age.items()),frozenset(f))
        if key in seen:
            return path[seen[key]:]
        seen[key]=len(path)
        a,h,w=step(age,f,(),k,3,'both',fb)
        path.append((age,f,w))
        if immortal:
            a=dict.fromkeys(age.keys()|a.keys(),k)
        age,f=a,h

def wp(c):
    return period([w for a,f,w in c])

def main():
    _,_,cycle=score_cycle((4,3,3,'both','ignite',60))
    nodes={'e','F#','f#','g'}
    for phase,(age,f,w) in enumerate(cycle):
        tiny={e:t for e,t in age.items() if set(e)<=nodes}
        sub=f & tiny.keys()
        c=orbit(tiny,sub)
        print(phase,'full',wp(cycle),'induced',wp(c),'eternal',wp(orbit(tiny,sub,immortal=True)),'off',wp(orbit(tiny,sub,'base')))
        print('subsets keeping W period 4',Counter(i for i in range(len(tiny)+1) for keep in combinations(tiny,i) if wp(orbit({e:tiny[e] for e in keep},sub.intersection(keep)))==4))
        if phase==0:
            for a,h,r in c:
                print(len(a),sorted(h),sorted(r))
        print('whole: disable ignition',wp(orbit(age,f,'base')))
if __name__=='__main__':
    main()


def switch(cycle,k,rule,mode,fb,freeze):
    results=Counter()
    for age,f,_ in cycle:
        known={}
        path=[]
        while (key:=(frozenset(age.items()),frozenset(f))) not in known:
            known[key]=len(path)
            a,f,w=step(age,f,(),k,rule,mode,fb)
            path.append(w)
            age=dict.fromkeys(a.keys()|age.keys(),k) if freeze else a
            assert len(path)<10000
        results[period(path[known[key]:])]+=1
    return dict(results)

if __name__=='__main__':
    for song,r,k,m,fb in [(60,3,3,'both','ignite'),(36,3,4,'both','suppress'),
                          (38,5,6,'active','suppress'),(38,5,8,'active','suppress')]:
        cfg=4,r,k,m,fb,song
        c=score_cycle(cfg)[2]
        print(cfg,'W',wp(c),'stop expiration',switch(c,k,r,m,fb,True),
              'stop feedback',switch(c,k,r,m,'base',False))
        if song==38:
            p=score_cycle((4,r,k,m,'protect',song))[2]
            print('same orbit with protected observations',
                  {(frozenset(g.items()),frozenset(f)) for g,f,_ in c}==
                  {(frozenset(g.items()),frozenset(f)) for g,f,_ in p})

def release12(k):
    c=score_cycle((8,3,k,'both','ignite',12))[2]
    base=score_cycle((8,3,k,'both','base',12))[2]
    print('12 from onset',k,wp(base))
    assert wp(c)==4 and wp(base)==2
    assert len({frozenset(g) for g,h,w in c})==1
    final=set()
    for j,(age,f,_) in enumerate(c):
        tail=orbit(age,f,'base',k=k)
        expected={154:14,39:14,157:2,34:2}[len(f)]
        for result in (tail,orbit(age,f,'base',True,k)):
            assert wp(result)==expected
            final.update(frozenset(g) for g,h,w in result)
        print('12',k,j,len(age),len(f),wp(tail),wp(orbit(age,f,'base',True,k)),
              len({frozenset(g) for g,h,w in tail}),min(len(w) for g,h,w in tail),max(len(w) for g,h,w in tail))

    assert len(final)==1 and len(next(iter(final)))==176

if __name__=='__main__':
    for k in (10,12):
        release12(k)
