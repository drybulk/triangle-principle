from madang.world import World
from madang.senses import sense_body,sense_hearing
import ctypes as C,sys,csv
from multiprocessing import Pool
lib=C.CDLL(sys.argv[1])
lib.init.restype=C.c_void_p
lib.destroy.argtypes=[C.c_void_p]
lib.tick.argtypes=[C.c_void_p,C.c_int,C.c_int]
lib.probe.argtypes=[C.c_void_p,C.c_int]

def sense(w):
    b=w.beings['guest']
    return float(sense_body(w,b)[0]),int(sense_hearing(w,b))

def edges(before,after):
    def q(x):return 3+max(0,min(8,round(2*x[0])+4)),12+x[1]//16
    return sum(1<<y for x,y in zip(q(before),q(after)) if x!=y)

def move(w,u,h):
    w.step({'guest':{'move':[[0,-1,1][u],0]},'other':{'speak':h}})
    return sense(w)

def run(s):
    lib.select_policy(["sole","cue","absent","miss"].index(sys.argv[2]))
    w=World(seed=s,sounds=True,edition=2)
    g=lib.init()
    try:
        w.add_being('guest',senses=('body','hearing'))
        w.add_being('other',senses=('body','hearing'),spawn=(-1.8,-1.,.05))
        for t in range(20):w.step({'guest':{'move':[.5,0]}} if 6<=t<16 else {})
        out=[]
        gap=5+4*((s//2)%2)
        for k in range(16):
            p,q=[lib.probe(g,u) for u in [1,2]]
            diff=p.bit_count()-q.bit_count()
            u=(1 if diff<0 else 2) if diff else 1+(s+k)%2
            h=[256,42][(k//2+s//4)%2]
            v=sense(w)
            alt=[]
            for a,b in [(0,h),(u,298-h),(u,h)]:
                f=w.fork()
                try:
                    assert sense(f)==v
                    alt.append(move(f,a,b))
                finally:f.close()
            lib.tick(g,1<<u,0)
            post=move(w,u,h)
            assert post==alt[2]
            row=[s,k,gap,u,h,p,q,*v,*post,*alt[0],*alt[1],edges(v,alt[0]),edges(v,alt[1])]
            prev=1<<u
            for j in range(1,gap-1):
                if j>1:w.step({});post=sense(w)
                e=edges(v,post)
                lib.tick(g,e,prev)
                row.append(e)
                prev=e
                v=post
            # Reserve one tick for releases, no extra physical step.
            lib.tick(g,0,prev)
            out.append(row+[0]*(10-gap))
        return out
    finally:lib.destroy(g);w.close()
if __name__=='__main__':
    with Pool(6) as pool:rows=pool.map(run,range(32 if sys.argv[2]=='sole' else 8))
    with open(('live' if sys.argv[2]=='sole' else sys.argv[2])+'.csv','w') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow('seed,k,gap,u,h,p,q,v,a,postV,postA,idleV,idleA,otherV,otherA,idle,other,e1,e2,e3,e4,e5,e6,e7,e8'.split(','))
        for r in rows:w.writerows(r)
