import csv,hashlib
from collections import Counter
from scenes import read,Path
def save(p,rows):
    with open(p,'w') as f:
        w=csv.DictWriter(f,list(rows[0]),lineterminator='\n');w.writeheader();w.writerows(rows)
def parts(pattern,fields):
    res=[]
    for p in sorted(Path('tmp').glob(pattern)):
        with p.open() as f:
            for row in csv.reader(f):
                assert len(row)==len(fields.split()),(p,row)
                res.append(dict(zip(fields.split(),map(int,row))))
    return res
def agg(rows,keys):
    return {key:sum(r[key] for r in rows) for key in keys.split()}
def tables():
    hrs=[1,2,4,8,16]
    p=parts('*.phase','mode t kept mask prevMask prevAct pivots count open cmd hidden set alt '+' '.join(f'{c}{h}' for h in hrs for c in ['s','a','both']))
    assert len(p)==21166+14472
    save('choice.csv',parts('*.choice','mode maskedTop top maskedPick pick n'))
    save('tail.csv',parts('*.tail','mode inputs ticks read transient period'))
    axes=[];windows=[]
    for m in [6,7]:
        s=[r for r in p if r['mode']==m]
        def count(label,b):
            axes.append(dict(mode=m,condition=label,n=len(b),opened=sum(r['open'] for r in b),
                             changed=sum(r['cmd']!=r['hidden'] for r in b),
                             chosen4=sum(r['cmd']==4 for r in b),masked4=sum(r['hidden']==4 for r in b),
                             added4=sum(not (r['alt']&8) and bool(r['set']&8) for r in b),
                             lost4=sum((r['alt']&8)>0 and not (r['set']&8) for r in b),
                             choices=sum(r['set'].bit_count() for r in b),
                             maskedChoices=sum(r['alt'].bit_count() for r in b)))
        count('all',s)
        for key in ('mask','prevMask','prevAct','count'):
            for i in sorted({r[key] if key in ['prevAct','count'] else int(bool(r[key]&~96)) for r in s}):
                count(key+str(i),[r for r in s if (r[key] if key in ['prevAct','count'] else int(bool(r[key]&~96)))==i])
        count('onlyHub',[r for r in s if r['pivots']==1])
        count('hubWithOthers',[r for r in s if r['pivots']&1 and r['count']>1])
        count('nonHubOnly',[r for r in s if r['count'] and not (r['pivots']&1)])
        for h in hrs:
            for c in ('s','a','both'):
                key=c+str(h);q=[r for r in s if r[key]!=-1]
                windows.append(dict(mode=m,omit=c,ticks=h,n=len(q),opened=sum(r['open'] for r in q),
                    lost=sum(r['open'] and not r[key] for r in q),gained=sum(not r['open'] and r[key] for r in q)))
    save('phase.csv',axes);save('omit.csv',windows)
    for name in ['single','multi']:
        fields='n diff inert via early readChange votes cmd maskedCmd toward4 away4 pivotPresentOnly pivotRemovedOnly netUp4Q netDown4Q openP pivotP useP maskedUseP openR pivotR useR maskedUseR'
        a=parts('*.'+name,'mode seed t group '+fields)
        assert len(a)==54
        save(name+'.csv',a)
        for m in (6,7):
            q=[r for r in a if r['mode']==m]
            print(name,m,agg(q,fields))
    sm=parts('multi*.sample','mode seed t group donorT tie openP pickP maskedP openR pickR maskedR')
    if sm:save('witness.csv',sm)
    refs={r['tape']:r['sha256_except_ns'] for r in read('../060/hashes.csv')}
    check=[]
    for tape in ('M6absentConfirmON-4','M7absentConfirmON-3'):
        p=Path('raw',tape+'.csv')
        digest=hashlib.sha256(b''.join(l.rsplit(b',',1)[0]+b'\n' for l in p.read_bytes().splitlines())).hexdigest()
        assert digest==refs[tape]
        check.append(dict(tape=tape,sha256_except_ns=digest,ticks=36000,rollback=72000))
    save('recovery.csv',check)
    assert len(read('gate.csv'))==16 and sum(int(r['identical']) for r in read('invariant.csv'))==153
if __name__=='__main__':tables()
