from analyze import *
a=read('runs');p=read('verified')
ref={(r['song'],r['anchor']) for r in read('../032/fixed') if r['anchor']}
assert len(ref)==259
for m in '012':
    s=[r for r in a if r['mode']==m]
    assert len(s)==259 and {key(r)[:2] for r in s}==ref
    assert all(bool(int(r['out']))!=bool(int(r['lost'])) for r in s)
    for k in ['wake','freshWake','everWake','maxGap','scoreG','scoreF','out','tailWake','tailIn','tail128new','tail128outNew','tail128via','unusedScore']:
        v=[int(r[k]) for r in s if k not in ('tailIn','tail128new','tail128outNew','tail128via') or int(r['out'])]
        print(m,k,sum(x>0 for x in v),sum(v),max(v))
    print('multiple',sum(int(r['wake'])>=2 for r in s))
    v=[r for r in p if r['mode']==m]
    for k in ['before','absent','birthNeeded','returnGone']:
        v=[r for r in v if r[k]=='1']
        print(k,len(v),len(set(map(key,v))),len(set(r['song'] for r in v)))
    print('pass',sorted(set(map(key,v))))
    print('both new',sum(r['new1']==r['new2']=='1' for r in v))
