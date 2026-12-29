import pandas as pd,hashlib
from pathlib import Path
def load(k,cols):
    return pd.concat([pd.read_csv(f'tmp/{m}.{k}',names=cols.split()) for m in (6,7)],ignore_index=True)
def save(df,name):df.to_csv(name+'.csv',index=False)
r=load('used','mode t maskedAction F04atDecision missAtWrite via45 F45afterAction W045 nextInput missNext nextRead absent plusOnly quiet04Only plusAndQuiet04')
g=load('guard','mode retained exposedBeats demotions read noTarget changed inert rollback')
save(g,'guard')
refs=pd.read_csv('../060/hashes.csv').set_index('tape')
for m,seed in [(6,4),(7,3)]:
    name=f'M{m}absentConfirmON-{seed}'
    f=Path(f'../061/raw/{name}.csv')
    assert hashlib.sha256(b''.join(l.rsplit(b',',1)[0]+b'\n' for l in f.read_bytes().splitlines())).hexdigest()==refs.loc[name,'sha256_except_ns']
    xs=pd.read_csv(f,keep_default_na=False)
    u=r['mode']==m
    a=xs.loc[r.loc[u,'t']]
    assert (a.action==4).all() and (a.C45==1).all() and (a.F45==0).all()
    assert (a.noC.values==r.loc[u,'maskedAction'].values).all()
    r.loc[u,'asleep']=a.sleep.ne('').values
    r.loc[u,'wake']=a.events.str.contains('wake').values
    r.loc[u,'eligible']=a.bend.isin(['eat','pick']).values
    r.loc[u,'nextPositive']=xs.loc[a.index+1,'sig'].gt(0).values
r['empty']=r.nextInput.eq(0)
r['pivotal']=r.maskedAction.ne(4)
r=r.astype('int64')
assert (r.missNext==r.W045*(1-r['empty'])).all()
assert (r.W045==1-r.F45afterAction).all() and (r.plusAndQuiet04==1).all()
save(r,'reads')
summary=[]
for k,x in [('all',r),('awake',r[r.asleep==0]),('asleep',r[r.asleep==1]),('pivotal',r[r.pivotal==1])]:
    for m,b in x.groupby('mode'):
        summary.append(dict(mode=m,subset=k,n=len(b),**b.drop(columns=['mode','t','maskedAction','via45','nextInput']).sum().to_dict()))
save(pd.DataFrame(summary),'response')
q=load('factor','mode t event s u mask out j k storage')
p=q[q.s==1]
assert ((p.out%2)==(p.j==0)).all() and ((p.out//128)==(p.k==0)).all()
pairs=[];ctrl=[]
for m,b in p.groupby('mode'):
    for tag,c in [('lost',b[(b.j==0)&(b.k!=0)]),('gained',b[(b.j!=0)&(b.k==0)])]:
        pairs.append(dict(mode=m,direction=tag,n=len(c),pairs=len(b),storage=c.storage.sum(),**{f'set{i}':((c.out//2**i%2)==(c.out//128)).sum() for i in range(8)}))
w=q[q.u==1].pivot(index=['mode','t','event'],columns='s',values='mask').reset_index()
assert (w.loc[w.event==0,0]==w.loc[w.event==0,1]).all()
for m,x in w.groupby('mode'):
    for f,y in [('all',x),('changedInput',x[x.event==1]),('noInput',x[x.event==0])]:
        for s in [0,1]:
            a=y[s]
            ctrl.append(dict(mode=m,subset=f,sense=s,n=len(a),**{f'act{i+1}':(a//2**i%2).sum() for i in range(4)},only4=(a==8).sum(),othersOnly=a.between(1,7).sum(),none=(a==0).sum(),all=(a==15).sum(),differ=(y[0]!=y[1]).sum()))
save(pd.DataFrame(pairs),'swap')
save(pd.DataFrame(ctrl),'factor')
save(w.groupby(['mode',0,1]).size().reset_index(name='n').rename(columns={0:'empty',1:'original'}),'interaction')
