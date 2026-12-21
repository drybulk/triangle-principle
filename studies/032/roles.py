"""Matched-state intervention scan. No history enters the transition."""
import sys,csv
from collections import defaultdict
from pathlib import Path
from multiprocessing import Pool
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from score import SONGS,play

M='*'
def step(g,obs=(),k=8):
    out=defaultdict(list)
    for b,c in g: out[b].append(c)
    w={(a,b,c) for (a,b),v in g.items() if v==k for c in out[b] if c!=a}
    h={(a,c) for a,b,c in w}
    new=h-g.keys()-set(obs)
    h.update(obs)
    r={e:v-1 for e,v in g.items() if v>1}
    r.update(dict.fromkeys(h,k))
    return r,w,new

def diff(g,h):
    return {e for e in g.keys()|h.keys() if g.get(e)!=h.get(e)}

def probe(g,h,m,seq,t,k,detail=False):
    times=[0]*5
    events=[]
    for j in range(1,17):
        obs=seq.get(t+j,set())
        a,w,n=step(g,obs,k);b,v,p=step(h,obs,k)
        cols=[{e for e in x if m not in e} for x in (n^p,w^v,a.keys()^b.keys())]
        cols+=[{e for e in w^v if e[1]==m},{e for e in n^p if e in a.keys()^b.keys() and m not in e}]
        for i,x in enumerate(cols):
            if x and not times[i]: times[i]=j
        if detail:events.append((j,sorted(obs),[sorted(x) for x in cols],sorted(n-p),sorted(p-n)))
        g,h=a,b
        if g==h:break
    return events if detail else times

def run(arg):
    s,mode,k=arg
    seq={t:o for t,_,o in play(s,4)}
    g={};rows=[];cnt=[0]*7
    for t,obs in seq.items():
        prev=g
        g=step(g,obs,k)[0]
        for x,y in sorted(obs):
            links={'A':set(),'B':{(M,x),(x,M)},'in':{(x,M)},'out':{(M,x)}}[mode]
            a=step(prev,obs|links,k)[0];b=step(prev,(obs-{(x,y)})|links,k)[0]
            cnt[0]+=1
            if a==b:continue
            cnt[1]+=1
            found=False
            for j in range(1,2*k+1):
                if t+j>len(seq):break
                o=seq[t+j]
                a=step(a,o,k)[0];b=step(b,o,k)[0]
                if a==b:break
                if a.get((x,y))!=b.get((x,y)):continue
                d=diff(a,b)
                mids=set.intersection(*map(set,d))-{x,y}
                if mode!='A':mids&={M}
                if not mids:continue
                if not found:cnt[2]+=1
                found=True
                # Distinct TTL histograms certify non-isomorphism even without labels.
                if sorted(a.values())==sorted(b.values()):continue
                for m in sorted(mids):
                    on=probe(a,b,m,seq,t+j,k)
                    off=probe(a,b,m,{},t+j,k)
                    if not any(z[4] and z[1] and z[3] and z[3]<=z[4] for z in [on,off]):continue
                    cut=lambda q:{e:v for e,v in q.items() if m not in e}
                    assert cut(a)==cut(b)
                    cnt[3]+=1
                    cnt[4]+=int(a.keys()==b.keys())
                    cnt[5]+=int({e for e in a if a[e]==k}=={e for e in b if b[e]==k})
                    cnt[6]+=int(len(d)==1)
                    rows.append([s['id'],mode,k,t,x,y,j,m,len(a),len(b),len(d),a.keys()==b.keys(),all(a.get(e)!=k and b.get(e)!=k for e in d),*on,*off])
                    break
                else:continue
                break
    return [s['id'],mode,k,*cnt],rows
if __name__=='__main__':
    with Pool(6) as pool,open('counts.csv','w') as f,open('roles.csv','w') as h:
        c=csv.writer(f,lineterminator='\n');r=csv.writer(h,lineterminator='\n')
        c.writerow('song mode k trials initial_diff matched pass sameG sameF one'.split())
        r.writerow('song mode k t x y lag m g h d sameG sameF onN onW onG onM onFresh offN offW offG offM offFresh'.split())
        for row,events in pool.imap(run,[(s,m,8) for s in SONGS for m in ('A','B')]):
            c.writerow(row);r.writerows(events)
