import csv
with open('post.csv') as f:rows=[{k:(v if k=='arm' else int(v)) for k,v in r.items()} for r in csv.DictReader(f)]
assert len(rows)==160
out=[]
for clock in range(10):
    group=[r for r in rows if r['clock']==clock]
    assert len(group)==16
    assert all(r['present']==r['removed'] and r['allRemoved']==r['targetRemoved'] for r in group)
    def n(k):return sum(r[k]>=0 for r in group)
    def count(k):return sum(bool(r[k]) for r in group)
    def four(k):return sum(bool(r[k]&8) for r in group)
    def changed(k):return sum(r[k]!=r['present'] for r in group)
    def earliest(k):return min((r[k] for r in group if r[k]>=0),default=-1)
    z=dict(clock=clock,trials=len(group),visible=count('diff'),stored4=four('storedPlus'),active4=four('activePlus'),C4=four('cPlus'),vote4=four('votePlus'),allPositive=sum(r['votePlus']==15 for r in group),nonTie=sum(r['ties']<4 for r in group),top4=sum(r['present']==4 for r in group),unique4=sum(r['present']==4 and r['ties']==1 for r in group),diffAct=sum(r['present']!=r['removed'] for r in group),changeNoC=changed('noC'),changeNoD=changed('noD'))
    for k in ['WH','WaH','PH','FH','voteT','actT','present4T','actNoCT','actNoDT','positive4T']:
        z['n_'+k]=n(k)
        z['first_'+k]=earliest(k)
    out.append(z)
with open('summary.csv','w') as f:
    w=csv.DictWriter(f,fieldnames=list(out[0]),lineterminator='\n')
    w.writeheader();w.writerows(out)
