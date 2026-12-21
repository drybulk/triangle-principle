from inspect32 import *
def table(f):
    with open(f+'.csv') as file:return list(csv.DictReader(file))
for mode in 'AB':
    rows=[r for r in table('roles') if r['mode']==mode]
    def ok(r,p):
        return int(r[p+'W'])>0 and 0<int(r[p+'M'])<=int(r[p+'Fresh'])
    assert all(ok(r,'on') for r in rows)
    print(mode,len(rows),len(set(r['song'] for r in rows)),sum(ok(r,'off') for r in rows))
    for r in rows:
        i,t,j=map(int,(r['song'],r['t'],r['lag']))
        m=r['m'];a,b,s=replay(i,t,r['x'],r['y'],j,m)
        d=diff(a,b)
        assert d and all(m in e for e in d)
        assert sorted(a.values())!=sorted(b.values())
        assert {e:v for e,v in a.items() if e not in d}=={e:v for e,v in b.items() if e not in d}
        if len(d)==1:
            # Check actual intervention on one premise, not just different totals.
            e,=d
            assert step({u:v for u,v in a.items() if u!=e},s.get(t+j+1,set()))==step({u:v for u,v in b.items() if u!=e},s.get(t+j+1,set()))
a,b,s=replay(8,48,'e-','f',8,M)
assert diff(a,b)=={(M,'f')} and a[M,'f']==1
for t in range(57,71):
    a,w,n=step(a,s[t]);b,v,p=step(b,s[t])
    if t==57:
        assert w-v=={('b-',M,'f')} and diff(a,b)=={('b-','f')}
        assert (a['b-','f'],b['b-','f'])==(8,6)
    if t==68:assert diff(a,b)=={('b-','c')} and a['b-','c']==1
    if t==69:assert ('a-','b-','c') in w-v and ('a-','c') in n-p
a,b,s=replay(40,50,'b','cc',8,M)
for t in range(59,70):
    before=a
    a,w,n=step(a,s[t])
    if t in (66,67):
        x,z,h=('g','cc','a') if t==66 else ('d','a','AA')
        if t==67:assert (M,'cc') not in before
        edited=before.copy();del edited[M,z]
        u=step(edited,s[t])[0]
        assert (x,M,z) in w and (x,z,h) in step(a)[1]-step(u)[1]
        for z in ('a','b','cc'):
            if (M,z) not in before:continue
            u=before.copy();del u[M,z]
            for j in range(t,70):u,_,born=step(u,s[j])
            assert (('d','f') in born)==(z!='a')
    if t==69:assert ('d','f') in n
