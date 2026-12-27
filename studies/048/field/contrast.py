"""Single action intervention in the unmodified Madang world, edition 2."""
from madang.world import World
from madang.senses import sense_body,sense_hearing
from multiprocessing import Pool
from statistics import mean
import csv
import itertools

N=32
H=8
def sense(w):
    guest=w.beings['guest']
    return float(sense_body(w,guest)[0]),int(sense_hearing(w,guest))

def branch(w,a,b):
    f=w.fork()
    try:
        out=[sense(f)]
        for k in range(H):
            f.step({'guest':{'move':[a,0]},'other':{'speak':b}} if k==0 else {})
            out.append(sense(f))
        return out
    finally:
        f.close()

def run(seed):
    w=World(seed=seed,sounds=True,edition=2)
    try:
        w.add_being('guest',senses=('body','hearing'))
        w.add_being('other',senses=('body','hearing'),spawn=(-1.8,-1.,.05))
        for t in range(20):
            w.step({'guest':{'move':[.5,0]}} if 6<=t<16 else {})
        out={(a,b):branch(w,a,b) for a,b in itertools.product((-1,1),(256,42))}
        assert all(v[0]==sense(w) for v in out.values())
        assert branch(w,1,256)==out[1,256]
        return out
    finally:
        w.close()

def q(t):
    v,h=t
    return max(0,min(8,round(2*v)+4)),h//16

def edge(v,k,j):
    x,y=q(v[k-1])[j],q(v[k])[j]
    return (x,y) if x!=y else None

def measure(l,r,k):
    dv=abs(l[k][0]-r[k][0])
    return (dv,dv>1e-6,l[k][1]!=r[k][1],
            *(q(l[k])[j]!=q(r[k])[j] for j in (0,1)),
            *(edge(l,k,j)!=edge(r,k,j) for j in (0,1)))

if __name__=='__main__':
    with Pool(4) as pool:
        data=pool.map(run,range(N))
    with open('readings.csv','w',newline='') as f:
        o=csv.writer(f,lineterminator='\n')
        o.writerow(['seed','move','otherSpeak','lag','speed','heard','speedBin','heardBin'])
        for seed,z in enumerate(data):
            for (a,b),v in z.items():
                for k,t in enumerate(v):
                    o.writerow([seed,a,b,k,*t,*q(t)])
    pairs={
        'moveQuiet':[(z[-1,256],z[1,256]) for z in data],
        'moveSpeak':[(z[-1,42],z[1,42]) for z in data],
        'otherSpeak':[(z[a,256],z[a,42]) for z in data for a in (-1,1)],
        'seedQuiet':[(data[i][a,256],data[i+1][a,256]) for i in range(0,N,2) for a in (-1,1)]}
    with open('contrast.csv','w',newline='') as f:
        o=csv.writer(f,lineterminator='\n')
        o.writerow(['contrast','lag','pairs','meanAbsSpeedDiff','speedDiffAbove1e-6','heardDiff','speedBinDiff','heardBinDiff','speedEdgeDiff','heardEdgeDiff'])
        for name,group in pairs.items():
            for k in range(1,H+1):
                dv,*flags=zip(*(measure(l,r,k) for l,r in group))
                o.writerow([name,k,len(group),mean(dv),*map(sum,flags)])
