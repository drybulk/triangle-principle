import pandas as pd
d=pd.concat([pd.read_csv(f) for f in ['prior.csv','tmp/events']])
assert len(d)==25*1536
d['bg']=d.bgD.gt(0)&d.status.eq('collision')
d['deniable']=d.priorMissD.gt(0)&d.status.eq('collision')
d['full']=d.free.eq(0)
d.groupby(['scene','gate','legacy','refute','status']).agg(n=('pair','size'),full=('full','sum'),bg=('bg','sum'),rescue=('rescue','sum'),prior=('deniable','sum'),priorRescue=('priorRescue','sum'),postC=('postC','sum')).to_csv('trace.csv')
