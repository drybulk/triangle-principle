import csv
from collections import defaultdict,Counter
def read(f):
    with open(f+'.csv') as s:return list(csv.DictReader(s))
def key(r):return (r['song'],r['anchor'],r['mode'])
def pairs(rows):
    past=[];loss={};wake={}
    for r in rows:
        c=r['c'];t=int(r['t']);event=r['event']
        if event=='loss':
            loss[c]=t;wake.pop(c,None)
        if event=='wake':wake[c]=r
        if event!='role':continue
        if c in wake:
            b=wake[c];tb=int(b['t'])
            for a in past:
                ta=int(a['t']);z=a['c'];d=loss.get(z,0)
                if z==c or ta+1>=tb or not int(b['fresh']):continue
                yield [*key(a),ta,a['x'],z,a['u'],a['fresh'],d,tb,b['x'],t,r['x'],c,r['u'],r['fresh'],int(ta<=d<tb),int(ta<=d<t)]
        past.append(r)
if __name__=='__main__':
    groups=defaultdict(list)
    for r in read('events'):groups[key(r)].append(r)
    with open('pairs.csv','w') as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow('song anchor mode t1 x1 c1 u1 new1 loss birth b t2 x2 c2 u2 new2 before byUse'.split())
        for g in groups.values():w.writerows(pairs(g))
    for m in '012':
        a=[r for r in read('runs') if r['mode']==m]
        for k in ['wake','freshWake','everWake','maxGap','scoreG','scoreF','out','tailWake','tail128new','tail128outNew','tail128via','unusedScore']:
            v=[int(r[k]) for r in a];print(m,k,sum(x>0 for x in v),sum(v),max(v))
        p=[r for r in read('pairs') if r['mode']==m]
        for q in [p,[r for r in p if int(r['byUse'])],[r for r in p if int(r['before'])]]:
            print('pairs',len(q),len(set(map(key,q))),len(set(r['song'] for r in q)))
