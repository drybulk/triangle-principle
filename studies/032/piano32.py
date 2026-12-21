"""Study 32. Real performance, fixed time, flat XOR protect."""
import sys,csv
from collections import defaultdict
from pathlib import Path
from importlib import import_module
H=Path(__file__).resolve().parent
sys.path.insert(0,str(H.parents[1]))
p=import_module('studies.029.piano')
seq=p.seq
D=96
K=384

class State:
    def __init__(self,g=None,q=None):
        self.g=g or {}
        self.q=q or {}
    def clone(self,drop=frozenset()):
        return State({e:v for e,v in self.g.items() if e not in drop},
                     {t:s-drop for t,s in self.q.items() if s-drop})
    def tick(self,t,ext):
        active=set().union(*self.q.values())
        due=self.q.pop(t,set())
        w=set()
        if due:
            out=defaultdict(list);inc=defaultdict(list)
            for a,b in self.g.keys()-active:
                out[a].append(b);inc[b].append(a)
            for a,b in due:
                w.update((a,b,c) for c in out[b] if c!=a)
                w.update((x,a,b) for x in inc[a] if x!=b)
        used={(x,y) for x,y,z in w}|{(y,z) for x,y,z in w}
        write=({(x,z) for x,y,z in w}-used)|ext
        born=write-ext-self.g.keys()
        if write:
            self.q[t+D]=write
            self.g.update(dict.fromkeys(write,t+K))
        for e in tuple(self.g):
            if self.g[e]==t:del self.g[e]
        return w,born,due,used
    def diff(self,r):
        d={e for e,v in self.g.items()^r.g.items()}
        for t in self.q.keys()|r.q.keys():d.update(self.q.get(t,set())^r.q.get(t,set()))
        return d

def snapshots():
    a,b=State(),State()
    for t in range(1392):
        ext=seq.get(t,set())
        w,n,d,u=a.tick(t,ext)
        v,l,q,r=b.tick(t,ext-{(49,77)} if t==792 else ext)
        if t==964:assert (49,73) in n-l
        if t==1060:assert (49,68) in n-l
        if t==1176:
            assert a.diff(b)=={(49,68),(49,73)} and (49,77) not in a.g.keys()|b.g.keys()
            assert not a.clone(a.diff(b)).diff(b)
            print(t,len(a.g),len(b.g))
            for e in sorted(a.diff(b)):
                print('single retained',e, fork(a.clone(a.diff(b)-{e}),b.clone(),t,True,1432))
            yield t,a.clone(),b.clone()
        if t==1391:
            assert (61,68,77) in w&v and (49,61,77) in w-v and (61,77) in u-r
            yield t,a,b

def fork(a,b,t0,cont,last):
    counts=[0]*2
    first=[0]*3
    data=[]
    for t in range(t0+1,last+1):
        ext=seq.get(t,set()) if cont else set()
        x=a.tick(t,ext);y=b.tick(t,ext)
        for i,(w,n,d,u) in enumerate((x,y)):
            counts[i]+=len(n)
            if t in (1424,1432):
                data.extend([int((73,61,77) in w),int((51,73,77) in w),int((51,77) in n),len(d),len(d&u),len(w),len(n),len((a,b)[i].g)])
        for k,z in enumerate((x[0]^y[0],x[1]^y[1],a.g.keys()^b.g.keys())):
            if not first[k] and any(49 not in e and 61 not in e for e in z):first[k]=t
    return first+counts+data

def run():
    (_,s,t),(i,a,b)=snapshots()
    e=(61,77)
    with open(H/'piano32.csv','w') as f:
        wr=csv.writer(f,lineterminator='\n')
        wr.writerow(['continue','cut49','edit','W_out','birth_out','G_out','nA_to2159','nB_to2159']+
           [f'{k}_{j}_{p}' for j in (1424,1432) for p in 'AB' for k in ('via61','Wtarget','born_target','due','read_due','W','birth','G')])
        for cont in (False,True):
            print('from 1176',cont,fork(s.clone(),t.clone(),1176,cont,1432))
            for cut in (False,True):
                drop={x for x in a.g if 49 in x} if cut else set()
                for edit in ('none','delete','same_age','cancel','swap'):
                    A,B=a.clone(drop),b.clone(drop)
                    if cut:
                        assert (A.g[e],B.g[e])==(1643,1775)
                        assert A.g.keys()==B.g.keys() and A.diff(B)=={e}
                        assert sum(map(len,A.q.values()))+1==sum(map(len,B.q.values()))
                    if edit=='delete':A=A.clone({e});B=B.clone({e})
                    if edit=='same_age':B.g[e]=A.g[e]
                    if edit=='cancel':B.q[1487].remove(e)
                    if edit=='swap':
                        B.q[1487].remove(e);A.q[1487].add(e)
                        A.g[e],B.g[e]=B.g[e],A.g[e]
                    if cut and edit=='delete':assert not A.diff(B)
                    z=fork(A,B,i,cont,2159)
                    print(cont,cut,edit,z[:5],z[5],z[13],z[22:24],z[30:32])
                    if edit in ('none','same_age'):assert z[22:24]==[0,0] and z[30:32]==[1,1]
                    if edit=='swap':assert z[22:24]==[1,1] and z[30:32]==[0,0]
                    if edit in ('cancel','delete'):assert z[22:24]==z[30:32]
                    wr.writerow([int(cont),int(cut),edit]+z)
if __name__=='__main__':run()
