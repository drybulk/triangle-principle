import csv
def rows(p):
    with open(p) as f:return list(csv.DictReader(f))
for name in ('post','summary'):
    old=rows('../../057/post/'+name+'.csv')
    now=[r for r in rows(name+'.csv') if int(r['clock'])<=3]
    assert old==now
tr=rows('post.csv')
ds=rows('delays.csv')
assert len(ds)==160 and len(tr)==160
for r in tr:
    if r['diff']=='0':
        assert r['mergeH']=='0'
        continue
    z=[s for s in ds if all(r[k]==s[k] for k in ('arm','seed','clock','t'))]
    assert len(z)==4
    assert min((int(s['first']) for s in z if int(s['changed'])),default=-1)==int(r['actT'])
    assert r['present']==r['removed']
    if int(r['clock'])==9:
        assert int(r['actNoDT'])<0
        assert r['actT']==r['actNoCT']
print('Clock rollback, paired interventions and time bins agree')
