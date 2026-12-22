import pandas as pd
a=pd.read_csv('cuts.csv')
ids=['song','pass','t','u']
a['pos']=a.D>0
for k in ['dropW','left','right','prior']:
    a[k+'Zero']=a[k]==0
    a[k+'Lost']=a[k]*a.D<=0
a['preserve']=a.priorKeepsG.eq(1)&a.priorZero
a['isolated']=a.preserve&a.dropWZero&a.leftZero&a.rightZero
a['eligible']=a.prior.notna()
a['solo']=a.routes.eq(1)
cols=['solo','dropWZero','leftZero','rightZero','eligible','priorZero','priorLost','preserve','isolated']
d=a.groupby(ids+['pos'])[cols].max().reset_index()
assert len(d)==682
d['n']=1
z=d.groupby(['pass','pos'])[['n']+cols].sum()
z.to_csv('ablation.csv');print(z.to_string())
print(a[a.isolated&a.pos&(a.Copy<=0)&(a.Rev<=0)].head(3).to_string())
print(a[a.isolated&~a.pos].head(2).to_string())
