from report import *
z=pd.read_csv('premise.csv')
out=[]
for (p,g),d in z.groupby(['pass','group']):
    for k in ('R','reverse','sourceOnly','leftover','commonG','intersect','missing','R-reverse'):
        v=d.R-d.reverse if k=='R-reverse' else d[k]
        v=v.to_numpy()/d.n.to_numpy()
        q=np.quantile(np.random.default_rng(35).choice(v,size=(10000,len(v))).mean(axis=1),[.025,.975])
        out.append(dict(listen=p,group=g,read=k,n=d.n.sum(),D=round((v*d.n).sum()),songs=len(v),avg=v.mean(),lo=q[0],hi=q[1]))
write(out,'premise_stats')
