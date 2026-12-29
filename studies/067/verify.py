import csv
from collections import defaultdict
def rows(name):
    with open(name+'.csv') as f:
        return list(csv.DictReader(f))
a=rows('gate')
assert len(a)==384
z=defaultdict(list)
for r in a:
    z[r['mode'],r['law'],r['bi'],r['seed']].append(r)
def total(rs,k):
    return sum(int(r[k]) for r in rs)
assert len(z)==192
passed=0
for rs in z.values():
    assert {r['half'] for r in rs}=={'0','1'}
    passed+=bool(total(rs,'up') and all(int(r['maxRun'])>=4 for r in rs))
assert passed==0 and not total(a,'exact') and not total(a,'reverse')
t=rows('trace')
assert total(t,'promote')==total(a,'up')==191
assert all(int(r['hitAtResponse']) and not int(r['entryAfter']) for r in t if int(r['promote']))
assert total(a,'fire')==12288 and total(a,'readC')==total(a,'accessibleC')==0
for bi in ['0','1']:
    sub=[r for r in a if r['bi']==bi]
    print(bi,{k:total(sub,k) for k in ['up','down','readC','births','fire','learn','exact']})
b=rows('guard')
assert total(b,'rollback')==36864 and total(b,'null')==512
assert total(b,'allocs')==0 and all(int(r['active']) for r in b)
print('changed',total(b,'active'))
for r in rows('hub'):
    if r['t']=='3':
        assert int(r['via40'])==int(r['stored4m'])==int(r['test'] in ('0','2'))
        if r['test'] in ('2','3'):
            assert r['stored2m']==r['stored4m']
