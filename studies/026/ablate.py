"""At the last effective tick only, replace feedback by the unchanged update.
The replay then resumes the original novelty-conditioned rule."""
from reference26 import step,previous,play,SONGS
from summary import fixed,here
from concurrent.futures import ProcessPoolExecutor
import csv

def trial(x):
    rate,r,k,m,fb,s,last=[x[name] for name in 'rate rule k mode feedback song last_change'.split()]
    score=[obs for t,_,obs in play(SONGS[s-1],rate)]
    def run(cancel):
        age,f={},set()
        seen={};path=[];effect=set()
        for i in range(max(len(score),last)+10001):
            if i>=max(len(score),last):
                state=frozenset(age.items()),frozenset(f)
                if state in seen:
                    return path[seen[state]:],effect
                seen[state]=len(path)
            obs=score[i] if i<len(score) else ()
            a,h,w=step(age,f,obs,k,r,m,fb)
            if i+1==last:
                b,j,_=previous.step(age,f,obs,k,r,m,'base')
                effect=h^j
                assert effect
                if cancel:a,h=b,j
            if i>=max(len(score),last):
                path.append((frozenset(age),frozenset(f),frozenset(w)))
            age,f=a,h
        raise RuntimeError(x)
    base,effect=run(False)
    alt,_=run(True)
    wg=lambda c:previous.period([w for g,h,w in c])
    graphs=lambda c:{g for g,h,w in c}
    assert wg(base)==x['wperiod'] and len(graphs(base))==1
    return (rate,r,k,m,fb,s,last,len(score),len(effect),wg(base),wg(alt),
            int(graphs(base)==graphs(alt)),int(set(base)==set(alt)),
            '|'.join(a+'>'+b for a,b in sorted(effect)))

if __name__=='__main__':
    with (here/'ablate.csv').open('w',newline='') as out, ProcessPoolExecutor(4) as pool:
        w=csv.writer(out,lineterminator='\n')
        w.writerow('rate rule k mode feedback song last_change score_ticks changed_edges original_W cancelled_W same_G same_GF_W_orbit effect'.split())
        w.writerows(pool.map(trial,fixed))
