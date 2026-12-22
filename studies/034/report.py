import csv
from collections import defaultdict, Counter
from statistics import mean
def aggregate():
    tmp=defaultdict(list)
    with open('raw.csv') as f:
        for r in csv.DictReader(f):
            tmp[r['mode']+r['m'],r['arm'],r['read'],int(r['song'])].append({k:float(v) for k,v in list(r.items())[6:]})
    return {k:{a:mean(x[a] for x in group) for a in group[0]} for k,group in tmp.items()}
def stats(d):
    h,n,y=d['h'],d['n'],d['y']
    return dict(P=h/n if n else 0,R=h/y,F1=2*h/(y+n),lift=h/d['expected'] if d['expected'] else 0,
                allP=h/(n+d['empty']) if n+d['empty'] else 0,allF1=2*h/(y+n+d['empty']),
                lateF1=2*d['lh']/(d['late']+d['ln']),earlyF1=2*d['eh']/(d['early']+d['en']))
def write(file,rows):
    with open(file+'.csv','w') as f:
        w=csv.DictWriter(f,rows[0].keys(),lineterminator='\n');w.writeheader()
        for r in rows:w.writerow({k:round(v,8) if isinstance(v,float) else v for k,v in r.items()})
def report():
    data=aggregate();combined=[];paired=[]
    assert len(data)==60*7*33
    for m,arm,read in sorted(set(k[:3] for k in data)):
        a=[data[m,arm,read,i] for i in range(1,61)]
        d={k:sum(x[k] for x in a) for k in a[0]}
        assert d['y']==10990
        combined.append(dict(model=m,arm=arm,read=read,**d,**stats(d)))
        if read not in ('G','F','extra','ever'):continue
        targets=[]
        if arm=='same':targets.extend([(m,u,read) for u in ('cold','other','mixed','tail')])
        if arm=='sameMix':targets.append((m,'coldMix',read))
        if arm in ('cold','same') and m[1]=='1':targets.append((m[0]+'0',arm,read))
        if arm=='cold' and m!='00' and read=='G':targets.append(('00',arm,read))
        for alt in targets:
            b=[data[alt+(i,)] for i in range(1,61)]
            for metric in ('F1','lateF1','allF1','P','R','lift'):
                diff=[stats(x)[metric]-stats(z)[metric] for x,z in zip(a,b)]
                paired.append(dict(model=m,arm=arm,read=read,vs='/'.join(alt),metric=metric,mean=mean(diff),win=sum(v>1e-10 for v in diff),loss=sum(v< -1e-10 for v in diff)))
    write('summary',combined);write('paired',paired)
    write('songs',[dict(model=m,arm=a,read=r,song=i,**x) for (m,a,r,i),x in data.items() if r=='G' and a in ('cold','same','tail','other')])
if __name__=='__main__':report()
