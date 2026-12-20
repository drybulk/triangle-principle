"""Independent per-premise activity restoration for the shared 38th piece."""
from reference27 import step, witnesses, play, SONGS, previous, HERE
from collections import Counter
import csv

def probe(a,f):
    seen={};path=[]
    while True:
        key=frozenset(a.items()),frozenset(f)
        if key in seen:
            cycle=path[seen[key]:]
            return {g for g,w in cycle},previous.period([w for g,w in cycle])
        seen[key]=len(path)
        b,h,w=step(a,f,(),5,3,'active','suppress','all')
        path.append((frozenset(a),w))
        a,f=b,h

def check():
    age,f={},set()
    for t,_,obs in play(SONGS[37],4):
        age,f,_=step(age,f,obs,5,3,'active','suppress','all')
    assert t==152
    graphs,wp=probe(age,f)
    assert wp==6
    stats=Counter()
    for t in range(153,172):
        g,h,w=step(age,f,(),5,3,'active','suppress','all')
        via=witnesses(age,f,3)
        count=Counter(e for a,b,c in w if (a,c) not in age for e in ((a,b),(b,c)))
        blocked=set(via)-h
        for (a,c),mids in via.items():
            if (a,c) in age or len(mids)<2:continue
            stats['events']+=1
            qualify,changed=set(),set()
            for b in mids:
                for e in ((a,b),(b,c)):
                    if e not in blocked or count[e]!=1:continue
                    qualify.add(b)
                    stats['tests']+=1
                    gs,p=probe(g,h|{e})
                    if p<=2:
                        stats['broken']+=1
                        if graphs==gs:
                            stats['same_G']+=1
                            changed.add(b)
            stats['two_paths']+=len(qualify)>1
            stats['both_same']+=len(changed)>1
            if len(changed)>1:
                assert (t,a,c,changed)==(157,'BB-','GG',{'AA-','FF'})
        age,f=g,h
    with (HERE/'events.csv').open() as src:
        row=next(x for x in csv.DictReader(src) if x['song']=='38' and x['stage']=='1' and x['multi']=='1' and x['k']=='5' and x['rate']=='4' and x['rule']=='3')
    assert stats=={k:int(row[k]) for k in stats}
    print(stats)
if __name__=='__main__':check()
