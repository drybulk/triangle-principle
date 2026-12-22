from observe import *
from multiprocessing import Pool
def one(args):
    name,mode,seed=args;L=LENGTH[name]
    rng=Random(360000+seed)
    counts=defaultdict(Counter);groups=defaultdict(Counter)
    for i,ts,x in worlds(name):
        seq=render(name,ts,x,mode,rng)
        for t,k,a,b,c,r,lag,d,h,q,first,clean,im in observe(seq,ts[-1],L):
            if not r:continue
            z=counts[k];z['n']+=1
            if q<0:continue
            z['h']+=1;z['q']+=q
            if not im:z['late']+=1;z['qlate']+=q
            if name=='text' and 0 not in (a,b,c):z['ns']+=1;z['qns']+=q
            if r==1:z['one']+=1;z['ca1']+=int(d=='ca')
            else:z['two']+=1;z['ca2']+=int(d=='ca')
            groups[i,k,a,b,c][r,d]+=1
    for (i,k,a,b,c),z in groups.items():
        u=z[1,'ca']+z[1,'ac'];v=z[2,'ca']+z[2,'ac']
        if u*v:
            counts[k]['paired']+=1
            counts[k]['delta']+=z[1,'ca']/u-z[2,'ca']/v
    return [[name,mode,seed,k]+[z[l] for l in cols] for k,z in sorted(counts.items())]
cols='n h q late qlate ns qns one ca1 two ca2 paired delta'.split()
if __name__=='__main__':
    name=sys.argv[1];size=int(sys.argv[2])
    with Pool(5) as pool,open('trials_'+name+'.csv','w') as f:
        w=csv.writer(f,lineterminator='\n');w.writerow(['world','mode','seed','type']+cols)
        w.writerows(one((name,'real',0)));f.flush()
        for rs in pool.imap(one,[(name,m,j) for j in range(size) for m in (['path','time','parts'] if name=='bach' else ['path','time'])]):
            w.writerows(rs);f.flush()
