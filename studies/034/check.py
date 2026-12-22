import sys
from pathlib import Path
from report import *
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'033'))
from verify import tick
from score import SONGS,play
def readrows(fn):
    with open(fn+'.csv') as f:return list(csv.DictReader(f))
def audit():
    s=readrows('songs')
    for i in (1,7,27):
        seq={t:v for t,_,v in play(SONGS[i-1])}
        for mode in (1,2,3):
            g={};h=n=0;known=set();proof=[]
            for t,o in seq.items():
                if o:
                    n+=len(g);h+=len(g.keys()&o)
                if mode==1:
                    w={(a,b,c) for (a,b),v in g.items() if v==8 for x,c in g if x==b and a!=c}
                    y={(a,c) for a,b,c in w}|o
                    for a,b,c in sorted(w):
                        if (a,c) in g.keys()|known|o or (a,c) not in seq.get(t+1,set()):continue
                        if sum(x==a and z==c for x,_,z in w)==1:proof.append((i,t,a,b,c,len(y)))
                    g={e:v-1 for e,v in g.items() if v>1}|dict.fromkeys(y,8)
                else:g,_=tick(g,o,mode-2)
                known|=o
            r=next(a for a in s if a['model']==str(mode)+'0' and a['song']==str(i) and a['arm']=='cold')
            assert (n,h)==(float(r['n']),float(r['h']))
            if proof:print('sole path',proof)
    for anchor,mode,t1,c1,t2,c2 in [('d',0,14,'d',33,'A'),('e-',1,17,'c',25,'A')]:
        g={}
        for t,o in seq.items():
            if t==8:o=o|{('*',anchor),(anchor,'*')}
            if t in [t1,t2]:
                z=c1 if t==t1 else c2
                r,_=tick(g,o,mode)
                h,_=tick({e:v for e,v in g.items() if e!=('*',z)},o,mode)
                print(anchor,t,'next',seq[t+1], 'gain/loss',(r.keys()-h.keys())&seq[t+1],(h.keys()-r.keys())&seq[t+1])
            g,_=tick(g,o,mode)
def verify():
    a=readrows('summary'); b=readrows('quarters')
    for m,key in zip('0123',['copy','G3','XOR','protect']):
        base=next(x for x in a if x['model']==m+'0' and x['read']=='G' and x['arm']=='cold')
        ctrl=next(x for x in b if x['read']==key and x['part']=='all')
        assert all(base[k]==ctrl[k] for k in ['n','h','y','empty'])
    for k in ('cold','same','other','mixed','tail','coldMix','sameMix'):
        rows=[x for x in a if x['arm']==k and x['read'] in ('G','extra')]
        for x in rows:
            if x['read']!='extra':continue
            y=next(v for v in rows if v['model']==x['model'] and v['read']=='G')
            z=next(v for v in rows if v['model']=='00')
            for col in ('n','h','empty'):assert abs(float(y[col])-float(z[col])-float(x[col]))<1e-4
    assert sum(int(r['reachable']) for r in readrows('boundary'))==8263
if __name__=='__main__':verify();audit()
