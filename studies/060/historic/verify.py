import csv
import hashlib
from pathlib import Path

def rows(name):
    with open(name) as f:
        return list(csv.DictReader(f))

world=rows('world.csv')
trials=rows('trials.csv')
old={(r['tape'],r['mode'],r['arm']):r for r in rows('../../059/cross.csv') if r['mode'] in ('5','6')}
assert len(old)==30 and len(trials)==180 and len(world)==30
tapes=sorted(set(r['tape'] for r in world))
for r in rows('../../054/tier/hashes.csv'):
    tape=r['arm']+'-'+r['seed']
    if tape not in tapes: continue
    p=Path('../../054/tier/raw')/(tape+'.csv')
    assert hashlib.sha256(b''.join(line.rsplit(b',',1)[0]+b'\n' for line in p.read_bytes().splitlines())).hexdigest()==r['sha256_except_ns']
for name in tapes:
    w=[r for r in world if r['tape']==name]
    assert len({r['beforeMask'] for r in w})==1
    for r in w:
        ate=r['act']=='4' and r['removed']=='0'
        assert int(r['eat'])==ate and float(r['signal'])==.25*ate
        assert bool(int(r['afterMask'])&32)==ate
for r in trials:
    baseline=old[r['tape'],r['mode'],r['arm']]
    assert all(r[k]==baseline[k] for k in ('winner','ties','t'))
    assert r['preC45']=='0'
    if r['removed']=='0':
        assert r['fixedUp']==baseline[['cancel','sub1','sub2','sub3','actual'][int(r['act'])]]
    if r['removed']=='1' or r['act']!='4':
        assert r['realUp']==r['postC45']=='0'
    else:
        assert r['realUp']==baseline['actual']
        assert int(r['postC45'])==int(r['realUp'])//16
for m in ('5','6'):
    b=[r for r in trials if r['mode']==m and r['removed']=='0']
    original=[r for r in b if r['act']=='4']
    substituted=[r for r in b if r['act'] in ('1','2','3')]
    print(m,'fixedUp substitutions',sum(int(r['fixedUp'])>0 for r in substituted),
          'actual C+',sum(int(r['realUp'])>0 for r in original),
          'pre sole 4',sum(r['winner']=='4' and r['ties']=='1' for r in original))
    assert all(not int(r['fixedUp']) or int(r['fixedUp'])==1<<int(r['act']) for r in substituted)
    assert all(r['Cread']=='0' for r in original)
    assert sum(int(r['fixedUp'])>0 for r in substituted)==(14 if m=='5' else 7)
    assert sum(int(r['realUp'])>0 for r in original)==(3 if m=='5' else 1)
    assert all(r['withoutD']=='4' for r in original)
