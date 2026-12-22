from report import *
d=defaultdict(Counter)
with open('control.csv') as f:
    for r in csv.DictReader(f):
        for k in ('all',r['part']):
            d[k,r['read']].update({i:float(r[i]) for i in list(r)[3:]})
rows=[]
for (part,name),c in d.items():
    h,y,n,e=c['h'],c['y'],c['n'],c['withinReachExpected']
    rows.append(dict(part=part,read=name,**c,P=h/n,R=h/y,F1=2*h/(n+y),lift=h/e if e else 0))
write('quarters',rows)
