from prepare import *
base=['id','row','a','b','c','both']
def pairs(d,m):
    if m=='scene':
        k=['id','t','b','c','both','age']
        l=d[d.r==1];r=d[d.r==2]
    elif m=='share':
        k=base;l=d[d.r==1];r=d[d.r==2]
    else:
        k=base+['r']+{'rows':['age'],'time':['steps'],'edges':['age','steps']}[m]
        l=r=d
    y=l.merge(r,on=k,suffixes=('1','2'))
    if m in ('rows','time','edges'):
        col=dict(rows='steps',time='age',edges='volume')[m]
        y=y[y[col+'1']>y[col+'2']].copy()
    y['g']=y.groupby(k if m=='scene' else base+(['r'] if m!='share' else [])).ngroup()
    return y
def controls(y,m):
    if m=='scene':
        yield 'all',y
        yield 'pitch6',y[(y.pitch1-y.pitch2).abs()<=6]
        return
    distant=((y.t1-y.t2).abs()>=y.far1)&(y.phrase1!=y.phrase2)
    tight=(y.density1==y.density2)&(y.lo1==y.lo2)&(y.hi1==y.hi2)&(y.lo1>=0)
    local=((y.density1-y.density2).abs()<=1)&((y.lo1-y.lo2).abs()<=6)&((y.hi1-y.hi2).abs()<=6)&(y.lo1>=0)&(y.lo2>=0)
    if m=='share':
        j=(y.steps1==y.steps2)&(y.bin1==y.bin2)
        e=j&(y.age1==y.age2)
        multi=(y.degree1>0)&(y.degree2>0)
        same=pd.Series([bool(a&b) for a,b in zip(y.peers1,y.peers2)],index=y.index,dtype=bool)
        for key,test in [('exactBoth',e),('strict',e&tight&same),('joint',j),('multi',j&multi),('sameD',j&same),('sameDLocal',j&same&local),('sameDFar',j&same&local&distant),('tight',j&tight),('local',j&local),('far',j&local&distant),('multiFar',j&multi&local&distant)]:
            yield key,y[test]
    else:
        yield 'all',y
        yield 'tight',y[tight]
        yield 'local',y[local]
        yield 'far',y[local&distant]
        yield 'far1',y[local&distant&(y.r==1)]
        yield 'far2',y[local&distant&(y.r==2)]
def score(y):
    a=dict(pairs=len(y),n=y.g.nunique(),units=y.id.nunique())
    if y.empty:return a
    for name in ['im','late','hit','four']:
        z=y.dropna(subset=[name+'1',name+'2'])
        v=z.groupby('g')[[name+'1',name+'2']].mean()
        delta=v.iloc[:,0]-v.iloc[:,1]
        a[name+'1'],a[name+'2']=v.mean()
        a[name]=delta.mean()
        if name=='four':a['n4']=len(v)
        if name=='late':a.update(pos=(delta>0).sum(),neg=(delta<0).sum())
    for h in '12':
        z=y[y['late'+h]==1].sort_values('delay'+h)
        if z.empty:continue
        wt=(1/y.groupby('g').g.transform('size')).loc[z.index]
        a['med'+h]=z['delay'+h].values[np.searchsorted(wt.cumsum(),wt.sum()/2)]
    return a
def main():
    out=[]
    for w in works:
        d=pd.read_pickle(w+'.pkl')
        for mode in ['scene','share','rows','time','edges']:
            y=pairs(d,mode)
            for k,z in controls(y,mode):
                for b in ([0,1] if w=='bach' else [0]):
                    out.append(dict(world=w,mode=mode,control=k,both=b,**score(z[z.both==b])))
    pd.DataFrame(out).to_csv('results.csv',index=False,float_format='%.8g')
if __name__=='__main__':main()
