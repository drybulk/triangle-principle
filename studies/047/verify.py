from csv import DictReader
import json

def rows(file):
    with open(file+'.csv') as f:
        return list(DictReader(f))
d={(r['arm'],r['kind'],int(r['phase']),int(r['delay'])):r for r in rows('action')}
assert len(d)==750
for lag in (128,256):
    for p in range(3):
        a=d['active','learn',p,lag]
        assert int(a['exact'])==288 and int(a['both'])==144
        assert int(a['drops'])==288*p
        assert int(a['before'])==0
        assert int(a['beforeOld'])==(288 if p else 0)
        assert int(d['pin','learn',p,lag]['exact'])==(0 if p else 288)
        assert int(d['active','gap',p,lag]['exact'])==(0 if p else 288)
        assert int(d['active','repeat',p,lag]['drops'])==0
        for k in ['noContact','hidden','relayOnly','direct']:
            assert int(d['active',k,p,lag]['exact'])==0
z=rows('context')
assert len(z)==64 and [(r['changeMask'],r['stableMask']) for r in z if int(r['allSix'])==24]==[('3','4')]
assert all(int(r['allSix'])==0 for r in z if int(r['alignedAbsent']))
t=rows('timing')
assert len(t)==102
for r in t:
    assert int(r['allSix'])==(0 if int(r['extraBlank']) else (24 if int(r['spacing']) else 8))
for r in rows('cut'):
    assert int(r['exact'])==(12 if r['cut']=='none' else 0)
for r in rows('gate/audit'):
    j=json.load(open('gate/'+r['engine']+'.json'))
    assert j['ok'] and len(j)==10 and all(v['ok'] for k,v in j.items() if k!='ok')
    assert r['chain'] in j['life']['what']
print('action, context, timing, cuts and gate records verified')
