"""Ablate each subset of the last effective suppressions in the silent interval."""
from reference26 import step,previous,SONGS,play
from itertools import combinations

def follow(a,h,freeze=False):
    seen={};path=[]
    while True:
        key=frozenset(a.items()),frozenset(h)
        if key in seen:
            c=path[seen[key]:]
            return previous.period([w for g,w in c]),{g for g,w in c}
        seen[key]=len(path)
        b,y,w=step(a,h,(),5,3,'active','suppress')
        path.append((frozenset(a),w))
        a,h=(dict.fromkeys(a.keys()|b.keys(),5) if freeze else b),y
        assert len(path)<10000

def experiment():
    age,f={},set()
    for t,_,obs in play(SONGS[37],4):
        age,f,_=step(age,f,obs,5,3,'active','suppress')
    assert t==152
    for _ in range(4):age,f,_=step(age,f,(),5,3,'active','suppress')
    a,h,w=step(age,f,(),5,3,'active','suppress')
    removed={(u,v) for u,b,v in w}-h
    print('suppressed',sorted(removed))
    print('ages before and after',[(e,age[e],a.get(e),e in f) for e in sorted(removed)],len(a))
    assert len(removed)==3
    print('new',sorted((u,b,v) for u,b,v in w if (u,v) not in age))
    _,target=follow(a,h)
    for i in range(4):
        for comb in combinations(sorted(removed),i):
            g=a|dict.fromkeys(comb,5)
            period,graphs=follow(g,h.union(comb))
            expected=2 if set(comb)&{('AA-','GG'),('FF','GG')} else 6
            pulse=follow(a,h.union(comb))
            age_only=follow(g,h)
            eternal=follow(a,h.union(comb),True)
            print('restore',comb,'period',period,'same G',graphs==target,'F only',pulse[0],pulse[1]==target,'age only',age_only[0],'eternal',eternal[0],len(next(iter(eternal[1]))))
            assert period==expected and graphs==target
            assert pulse==(expected,target) and age_only[0]==6 and eternal==(expected,{frozenset(a)})
if __name__=='__main__':experiment()
