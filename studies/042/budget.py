from report import d,q,pd,k
s=d[d.cut.str.startswith('single')].copy()
keys=['clock','rule','ttl','song','row','pivot']
for v in [s,q]:
    v['delta']=v.ranked-v.cutScore
    v['win']=v.ranked>v.baseline;v['loss']=v.ranked<v.baseline
def common(z,key):
    return z.groupby(keys)[key].transform('sum')==3
# One uniformly chosen actual path per scene and arm.
a=s.groupby(keys+['arm']).mean(numeric_only=True).reset_index()
a['active']=1
a=a[common(a,'active')]
a.groupby(k)[['active','lost','future','late','gain','delta']].sum().round(5).to_csv('one.csv')
b=q[(q.valid==1)&common(q,'eligible')]
b.groupby(k)[['eligible','uniform','ranked','baseline','win','loss']].sum().round(5).to_csv('common.csv')
q[q.delayed==1].groupby(k)[['delayed','Dchange','Dhit','Dbase','Dscore','Dcut']].sum().round(5).to_csv('delayed.csv')
q[q.distinct==1].groupby(k)[['read','paths','write','future','late','change','hitChange']].sum().to_csv('distinct.csv')
assert (s.paths==1).all()
assert (s.groupby(keys+['arm']).size().sum()==q.paths.sum())
assert not (q[(q.until==1)].change).any()
