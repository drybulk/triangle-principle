import pandas as pd
def read(name):return pd.read_csv(name+'.csv')
def compare(a,b,keys,cols):
    x=a.sort_values(keys).reset_index(drop=True)
    y=b.sort_values(keys).reset_index(drop=True)
    for col in keys+cols:
        assert list(x[col])==list(y[col]),col
for name,keys in [('mixed',['scene','mode','seed','arm']),('field',['seed','window']),('bundles',['song','lap'])]:
 a,b=read(name),read('../071/'+name)
 for gate in [1,4,5]:
  for legacy,local in [(0,2),(1,0)]:
   q=a.query('gate==@gate and legacy==@legacy and refute==0')
   r=b.query('gate==@gate and local==@local')
   compare(q,r,keys,[x for x in q if x in r and x not in keys])
 assert not a.query('refute==0').refuted.sum()
 assert a.query('refute==1').refuted.sum()>0
for k in range(10):
 compare(read('music').query('k==@k'),read('../071/music').query('k==0'),['song','lap'],'n h one full external'.split())
g=read('guard')
assert g.rollback.sum()==36864 and g.null.sum()==512 and g.nullRefute.sum()==512 and not g.allocs.sum()
assert g[['active','refute','priority','sufficient']].min().min()>0
a=read('trace')
assert (a.groupby(['scene','gate','legacy','refute']).n.sum()==1536).all()
assert a.query('legacy==-1 and status=="collision"').priorRescue.sum()==76
assert len(read('madang'))==4 and read('wrapper').same.sum()==4
assert (read('summary').query('scene==0 and gate==1 and legacy==1 and arm==1')['pass']==48).all()
print('OK')
