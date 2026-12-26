import pandas as pd
import numpy as np
d=pd.read_csv('ticks.csv')
s=pd.read_csv('structure.csv')
c=pd.read_csv('causal.csv',keep_default_na=False)
K=['xor','k','arm']
Y=K+['song']
def save(q,name):q.round(7).to_csv(name+'.csv')
assert (d.groupby(K).size()==4381).all() and (d.groupby(K).truth.sum()==10990).all()
assert (d.Un<=d.Rn).all() and (d.Rn<=d.Gn).all()
assert (c.span==c.stay).all()
assert (s.long64==0).all()
s['capacity']=s.cap*s['T']
s['peakFrac']=s.peakG/s.cap
s['longFrac']=s.peakLong/s.cap
s['silent']=s.G64==0
s['full']=s.cap==s.peakG
S=s.groupby(K)[['capacity','sumG','birth','decay','regrow','promote','sumLong','G64','silent','full']].sum()
S['density']=S.sumG/S.capacity
S['peak']=s.groupby(K).peakFrac.max()
S['peakLong']=s.groupby(K).longFrac.max()
save(S,'storage')
for x in ['G','R','U','F']:
    d[x+'pick']=d[x+'one'].where(d[x+'n']>0,d.Bone)
    d[x+'available']=d[x+'n']>0
    d[x+'uniform']=d[x+'h']/d[x+'n'].clip(lower=1)
cols=['Gn','Gh','Gpick','Gavailable','Guniform','Bn','Bh','Bone','Fn','Fh','Fpick','Dn','Dh']
g=d.groupby(K)[cols].sum()
g['precision']=g.Gh/g.Gn
g['recall']=g.Gh/10990
save(g,'scores')
save(d.groupby(Y)[cols].sum(),'songScores')
A=d.query("arm=='fixed'").copy()
names=['Rn','Rh','Rpick','Ravailable','Un','Uh','Upick','Uavailable','pairs','read','control']
for x in 'RU':
    A[x+'ref']=A[x+'n']*A.Guniform
    A[x+'gt']=A[x+'h']>A[x+'ref']+1e-9
    A[x+'lt']=A[x+'h']<A[x+'ref']-1e-9
    names.extend([x+'ref',x+'gt',x+'lt'])
save(A.groupby(Y)[names].sum(),'songA')
a=A.groupby(K)[names].sum()
save(a,'A')
print(a.to_string())
rows=[]
for (rule,k),q in d.groupby(K[:2]):
    def get(m):return q[q.arm==m].set_index(['song','t'])
    for arm in ['world2','world4']:
        for alt in ['fixed','noRenew','short'+arm[-1],'repeat'+arm[-1],'all'+arm[-1]]:
            x,y=get(arm),get(alt)
            assert x.index.equals(y.index)
            z=np.minimum(x.Gn,y.Gn)
            common=(z>0)&(x.Bn>0)
            for i,X in x.groupby(level=0):
                j=X.index;Y1=y.loc[j];b=z.loc[j];m=common.loc[j]
                rows.append(dict(xor=rule,k=k,arm=arm,ref=alt,song=i,budget=b.sum(),eq=(b*X.Guniform).sum(),other=(b*Y1.Guniform).sum(),
                    eligible=m.sum(),one=X.Gone[m].sum(),otherOne=Y1.Gone[m].sum(),past=X.Bone[m].sum(),
                    allOne=X.Gpick.sum(),allOther=Y1.Gpick.sum(),allPast=X.Bone.sum()))
r=pd.DataFrame(rows);r['wins']=r['eq']>r.other+1e-8;r['losses']=r['eq']<r.other-1e-8
save(r.set_index(K+['ref','song']),'songB')
B=r.drop(columns='song').groupby(K+['ref']).sum()
save(B,'B')
C=c.copy()
C['count']=1
for v in 'span exposed used uniqueW novel'.split():C[v]=(C[v]>0).astype(int)
cc=C.groupby(K)[['count','span','exposed','used','uniqueW','novel','plus','minus']].sum()
cc['songs']=C[C.novel==1].groupby(K).song.nunique()
save(cc,'long')
print(cc)
print(g.loc[(slice(None),slice(None),['fixed','world2','world4']),['Gn','Gh','Gpick','Bone','precision']])
v=pd.read_csv('strata.csv')
v['w']=v.selected>v.control+1e-8;v['l']=v.selected<v.control-1e-8
v=v.groupby(['xor','k','group','level']).sum().drop(columns='song')
save(v,'matched')
f=c.groupby(K)[['follow','plus','minus','countEq','eq','cutEq']].sum()
save(f,'effects')
print(v.query('group==1').round(2))
print(f.round(2))
w=c[c.span>0].copy()
for j in ['joint','oldhit','novel']:w[j]=w[j].gt(0).astype(int)
w['available']=1
a=w.groupby(K)[['available','replaced','novel','joint','oldhit']].sum()
a['songs']=w[w.joint==1].groupby(K).song.nunique()
save(a,'origin')
print(a)
