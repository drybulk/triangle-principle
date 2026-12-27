"""Run after study.cpp and test.cpp, with pandas."""
import pandas as pd

def read(path):
    return pd.read_csv(path+'.csv',keep_default_na=False)

r=read("results")
keys=list(r.columns[:6])
assert len(r)==6*1728 and not r.duplicated(keys).any()
tail=read('../048/tail').rename(columns={'deltaPair':'diffPair'})
idx=keys+['start','period','Wperiod','Gpair','Wpair','Ppair','diffPair']
assert len(tail)==len(r.merge(tail,on=idx))==5184
cols=[]
for metric in ['G','W','P','diff','L','pre']:
    for wait in [16,128]:
        k=metric+str(wait)
        r[k]=(r[k+'u']==1)&(r[k+'v']==2)
        cols.append(k)
    for lab,v in [('Any',1),('All',r.period)]:
        k=metric+lab
        r[k]=r[metric+('Pair' if metric in ['diff','pre'] else 'pair')]>=v
        cols.append(k)
r['on']=r.extra>0
r['runs']=1
b=r[r.noise!='common']
def export(df,groups,out,fields):
    df.groupby(groups)[fields].sum().to_csv(out+'.csv')
tot=['runs','on']+list(r.columns[7:18])+cols
export(b,['arm'],'summary',tot)
export(r,['arm','noise','lag','interval','laps'],'grid',tot)
base=read('../048/raw')
for w in (16,128):
    for mode in 'GWP':
        old=base[(base.split==0)&(base.wait==w)&(base.readout==mode)]
        k=mode+str(w)
        x,y=r[k+'u'],r[k+'v']
        def plus(a,b):return a.astype(int)+b.astype(int)
        v=r.assign(hit=plus(x&1>0,y&2>0),opposite=plus(x&2>0,y&1>0),
            background=sum((z&mask>0).astype(int) for z in [x,y] for mask in [4,8]),
            only=plus(x==1,y==2),both=r[k].astype(int),empty=plus(x==0,y==0),different=(x!=y).astype(int))
        fields=['hit','opposite','background','only','both','empty','different']
        ag=v.groupby(keys[:-1],as_index=False)[fields].sum()
        assert len(ag.merge(old,on=keys[:-1]+fields))==len(old)==216
a=read('ablate')
export(a[a.noise!='common'],['arm','noise','cut'],'cuts',list(a.columns[7:]))
for cut in ['none','all']:
    z=a[a.cut==cut].copy()
    if cut=='all':z.arm='pin'
    match=z.merge(r,on=keys)
    assert len(match)==len(z)==3456
    for m in ['G','W','P','diff','L','pre']:
        assert (match[m]==match[m+'128']).all()
q=read('probe')
q['xy']=(q.U%4==1)&(q.V%4==2)
q['runs']=1
export(q,['arm','noise','lag','bg'],'natural',['runs','clean','xy','added','contrast'])
z=q.groupby(keys)[['clean','xy','added','contrast']].min()
assert not z[["clean","added","contrast"]].to_numpy().any()
assert not z.loc[["hit","sole"],"xy"].any()
s=read('single')
assert len(s)==152
assert (s[s.noise=='early'].cutW==0).all()
assert (s[s.noise=='none'].cutW==1).all()
assert not b[b.interval==17].on.any()
print('Verified 5184 tails, 1296 aggregate rows and rollback.')
