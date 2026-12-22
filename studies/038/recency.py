from compare38 import *
out=[]
for w in works:
    y=pairs(pd.read_pickle(w+'.pkl'),'share')
    for name,v in controls(y,'share'):
        if name not in ('joint','sameDLocal'):continue
        for last,z in v[v.both==0].groupby(v.lag1==v.age1):
            assert (z.lag1>=z.age1).all()
            out.append(dict(world=w,control=name,last=last,**score(z)))
pd.DataFrame(out).to_csv('recency.csv',index=False,float_format='%.8g')
