import csv,hashlib
from pathlib import Path
def rows(f):
    with open(f) as data:return list(csv.DictReader(data))
def save(f,data):
    with open(f,'w') as out:
        w=csv.DictWriter(out,list(data[0]),lineterminator='\n')
        w.writeheader();w.writerows(data)
for r in rows('../054/tier/hashes.csv'):
    p=Path('../054/tier/raw')/(r['arm']+'-'+r['seed']+'.csv')
    assert hashlib.sha256(b''.join(line.rsplit(b',',1)[0]+b'\n' for line in p.read_bytes().splitlines())).hexdigest()==r['sha256_except_ns']
def sums(rs,keys):return {k:sum(int(r[k]) for r in rs) for k in keys.split()}
def group(rs,keys):
    g={}
    for r in rs:g.setdefault(tuple(r[x] for x in keys.split()),[]).append(r)
    return g
roll=rows('runs.csv')
base=group(rows('../058/replay.csv'),'arm seed clock')
for r in roll:
    if r['mode']=='0':
        b=base[r['arm'],r['seed'],r['clock']][0]
        assert all(b[k]==r[k] for k in ('up','down','Gsum'))
src=rows('paths.csv');outputs=[];parts=[]
for r in src:
    assert int(r['pivots'])==sum(int(r[k]) for k in 'I10 both10 W10 I01 both01 W01'.split())
    assert not int(r['F45']) or int(r['W45mask'])
    r['phase']='after' if r['kind'] in ('query','held') else r['kind']
    r['block']=int(r['F45']==r['F04']=='1')
    r['overlap']=int(r['block'] and r['I04']==r['W04']=='1')
    r['wOnly']=int(r['block'] and r['I04']=='0')
    if r['phase']=='after' and r['mode']=='0':
        b=next(b for b in rows('../058/post/post.csv') if all(r[k]==b[k] for k in ('arm','seed','clock','t')))
        for f,k in [('F45','activePlus'),('G45','storedPlus')]:assert int(r[f])==int(b[k])>>3
for (mode,c,kind),rs in group(src,'mode clock phase').items():
    assert len(rs)==(5 if kind=='repeat' else 16)
    parts.append(dict(mode=mode,clock=c,phase=kind,n=len(rs),held=sum(r['kind']=='held' for r in rs),**sums(rs,'pivots I10 both10 W10 I01 both01 W01 G45 F45 F04 path4 block overlap wOnly C45')))
save('origins.csv',parts)
for (mode,c),rs in group(roll,'mode clock').items():
    assert len(rs)==12
    p=[r for r in rows('probe.csv') if r['mode']==mode and r['clock']==c]
    assert len(p)==25
    tot=sums(rs,'up down correct wrong filtered C45ticks C45available')
    assert tot['correct']==sum(int(r['upMask'])==16 and r['replaceAction']=='4' for r in p)
    outputs.append(dict(mode=mode,clock=c,**tot,cancel=sum(r['replaceAction']=='0' and int(r['upMask'])>0 for r in p),substitute=sum(r['replaceAction'] in '123' and int(r['upMask'])==1<<int(r['replaceAction']) for r in p)))
save('summary.csv',outputs)
mus=rows('tmp/songs.csv');assert len(mus)==60*3*7*5*3
data=[]
for (arm,m,c,lap),rs in group(mus,'arm mode clock lap').items():
    assert len(rs)==60
    diffs=[float(r['eq'])-float(r['ref']) for r in rs]
    total={k:round(sum(float(r[k]) for r in rs),8) for k in ['one','eq','ref']}
    data.append(dict(arm=arm,mode=m,clock=c,lap=lap,**total,W=sum(d>1e-8 for d in diffs),L=sum(d< -1e-8 for d in diffs),**sums(rs,'full up down used ticks')))
    if m==c=='0':
        b=next(b for b in rows('../058/chorale/chorale.csv') if b['arm']==arm and b['lap']==lap)
        assert abs(total['one']-float(b['one']))<1e-6 and int(b['fullTicks'])==data[-1]['full']
save('chorale.csv',data)
save('paired.csv',[r for r in mus if r['clock']=='0' and r['lap']=='3' and r['mode'] in ['5','6']])
causes=rows('causes.csv')
assert len(causes)==185
for r in causes:
    assert int(r['fresh45'])+int(r['refire45'])==int(r['F45'])
    assert not int(r['F45']) or int(r['W45mask'])
    assert not int(r['fresh45']) or not int(r['previousG45'])
eligible=[r for r in src if r['mode']=='0' and r['phase']=='repeat' and r['path4']=='1']
assert sums(eligible,'pivots I10 W10 W01')==dict(pivots=84,I10=5,W10=38,W01=41)
assert len(rows('local.csv'))==240 and len(rows('cross.csv'))==45
for r in rows('cross.csv'):
    assert not int(r['actual']) or r['actual']=='16'
    if r['tape'].split('-')[0]==r['arm']:
        assert int(r['actual'])==next(int(q['upMask']) for q in rows('probe.csv') if q['clock']=='0' and q['mode']==r['mode'] and q['arm']+'-'+q['seed']==r['tape'] and q['replaceAction']=='4')
for (arm,k),rs in group(rows('direction.csv'),'arm condition').items():
    assert len(rs)==60
    if k=='2':continue
    q=next(r for r in data if r['arm']==arm and r['mode']==str(6*int(k)) and r['clock']=='0' and r['lap']=='3')
    assert abs(sum(float(r['one']) for r in rs)-q['one'])<1e-6
assert len(roll)==420 and len(src)==1295
assert len(rows('probe.csv'))==875
for r in rows('local.csv'):
    if r['history']=='0' and r['contact']==r['priority']=='0' and r['tape'].startswith(r['arm']+'-'):
        assert r['credited45']=='0'
