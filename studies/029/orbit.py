from study import *
import csv
from collections import Counter
rows=[d for d in csv.DictReader(open(here/'results.csv')) if d['song']=='1' and d['clock']=='local' and d['policy']=='2']
data=''.join(case(1,int(d['seed']),int(d['entry'])) for d in rows)
raw=subprocess.check_output(['/tmp/orbit29'],input=data,text=True)
hist=Counter()
names,_=r.bach(1)
special=[];controls=[];ttl=[]
for line in raw.splitlines():
    seed,label,index,p=line.split(',')
    if label=='summary':controls.append((seed,index,p,*ttl));ttl=[]
    elif label=='ttl':ttl.append(p)
    elif label!='W' and int(p)==2590:
        a,b=divmod(int(index),len(names));special.append((seed,label,names[a],names[b]));hist[seed,label,int(p)]+=1
    else:hist[seed,label,int(p)]+=1
with open(here/'orbit.csv','w') as f:
    print('seed,projection,period_quarters,count',file=f)
    for (s,l,p),v in sorted(hist.items()):print(s,l,p,v,sep=',',file=f)
with open(here/'special.csv','w') as f:
    print('seed,projection,a,b',file=f)
    for s in special:print(*s,sep=',',file=f)
with open(here/'reset.csv','w') as f:
    print('seed,minimum,births,ttl7_w,ttl9_w',file=f)
    for s in controls:print(*s,sep=',',file=f)
