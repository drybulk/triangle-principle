from match import *
p=pd.read_csv('paths.csv')
real=pd.read_csv('matched.csv')
out=[]
for (w,m,b),v in p.groupby(['world','mode','both']):
    z=real[(real.world==w)&(real['mode']==m)&(real.side==('both' if b else 'one'))].iloc[0]
    r=v[v.seed==0].iloc[0]
    assert z.n==r.n
    if not r.n:continue
    assert np.isclose(r['diff'],z['diff']) and np.isclose(r.late,z.diffLate)
    q=v[(v.seed>0)&(v.n>0)]
    out.append(dict(world=w,mode=m,both=b,n=r.n,obs=r['diff'],valid=len(q),avg=q['diff'].mean(),ge=(q['diff']>=r['diff']).sum(),late=r.late,avgLate=q.late.mean()))
save(out,'path_summary')
