import csv,hashlib
from pathlib import Path

def rows(name):
    with open(name) as f:return list(csv.DictReader(f))
def save(name, data):
    with open(name,'w') as f:
        w=csv.DictWriter(f,fieldnames=list(data[0]),lineterminator='\n')
        w.writeheader();w.writerows(data)

for r in rows('../054/tier/hashes.csv'):
    p=Path('../054/tier/raw')/(r['arm']+'-'+r['seed']+'.csv')
    assert hashlib.sha256(b''.join(line.rsplit(b',',1)[0]+b'\n' for line in p.read_bytes().splitlines())).hexdigest()==r['sha256_except_ns']
tr=rows('replay.csv')
supp=rows('support.csv')
key=lambda r:(r['arm'],r['seed'])
assert len(tr)==48 and len(supp)==4*21*4
old={key(r):r for r in rows('../056/replay.csv') if r['encoding']==r['multi']=='0'}
read={key(r):r for r in rows('../055/read.csv') if r['mode']=='pre_all'}
for r in tr:
    if r['clock']=='0':
        ref=old[key(r)]
        assert all(r[k]==ref[k] for k in ref.keys()&r.keys())
        assert read[key(r)]['ticks']==r['rawVotes'] and read[key(r)]['nonTie']==r['nonTie']
    else:assert 0<int(r['pausedBeats'])<72000 and int(r['ageing'])>0
orig=rows('origin.csv')
both=[r for r in rows('../056/support.csv') if r['encoding']=='0' and r['multi']=='2' and r['action']=='4' and r['sign']=='5']
assert len(orig)==len(both)==13
for r in orig:
    b,=[z for z in both if key(r)==key(z) and r['t']==z['t']]
    assert (r['stored'],r['active'])==(b['second'],b['secondF'])
totals=[];repeat=[]
for k in '0123':
    t=[r for r in tr if r['clock']==k]
    act=[r for r in supp if r['clock']==k and r['action']=='4' and r['sign']=='5']
    assert len(act)==13 and all(r['prev']=='4' and r['firstF']=='1' for r in act)
    assert sum(r['lastPlus']=='-1' and r['births45']=='0' for r in act)==8
    pairs=[r for r in act if r['lastPlus']!='-1']
    assert len(pairs)==5
    repeat.extend(pairs)
    z={'clock':k,'first':8,'repeated':5,'stored':sum(int(r['second']) for r in pairs),
       'both_active':sum(int(r['secondF']) for r in pairs),'eligible10':sum(int(r['path']) for r in pairs),
       'sole10':sum(r['path']==r['num']=='1' for r in pairs)}
    for m in ('up','down','actionC','droppedC','Creads','rawVotes','nonTie','unique','opportunities','use','paused','ageing','pausedBeats'):
        z[m]=sum(int(r[m]) for r in t)
    z['peak']=max(int(r['maxG']) for r in t)
    z['meanG']=round(sum(int(r['Gsum']) for r in t)/432000,4)
    z['maxAge45']=max(int(r['maxAge']) for r in t)
    totals.append(z)
save('repeated.csv',repeat)
save('summary.csv',totals)
