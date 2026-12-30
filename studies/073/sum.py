import pandas as p
a=p.read_csv('runs.csv')
g=a.groupby(['scene','slots','rule','arm'])
d=g['exact firm hold cut drop full wGood wNeed wHit wFP bgFail uFail pass strong bothU noBG allW allOld freed keptSlots exactPair refresh coinc isolated matched'.split()].sum()
d['peak']=g.peak.max();d['any4']=g.stable8.apply(lambda v: (v>=4).sum());d['min']=g.minWidth.min();d['max']=g.maxWidth.max()
d.to_csv('summary.csv')
assert len(a)==3456
x=a.query('slots==9 and arm==1 and rule==0')
assert x.groupby('scene').matched.sum().tolist()==[24,23,22]
assert (x.matched*x.strong).groupby(x.scene).sum().tolist()==[24,20,18]
assert x.query('scene>0').noBG.sum()==0 and x.query('scene>0').wNeed.sum()==1536
b=p.read_csv('experience.csv')
assert b.groupby(['slots','vary','seed']).last4.min().groupby(level=[0,1]).sum().tolist()==[0,6,0,6]
