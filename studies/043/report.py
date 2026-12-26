import pandas as pd
import numpy as np
D=pd.read_csv('events.csv',keep_default_na=False)
K=['rate','xor','k']
Y=K+['song']
T=pd.read_csv('tally.csv')
assert len(D)==T['first'].sum()
assert T.second.sum()==(D.must>0).sum()
D['strong']=D.must>0
D['live']=D.uses>0
D['later']=D.lag>0
D['order']=(D.reverse>=0)&(D.reverse!=3)
D['both']=(D.ab>0)&(D.bc>0)
D['lostRev']=D.reverse==0
D['lostJoin']=D['join']==0
D['old']=D.expired>0
D['dual']=D.old&D.both
D['firstTime']=(D.ab==0)|(D.bc==0)
D['pivotSwitch']=(D.other>0)&D.lostRev
D['samePair']=D.both&(D.ab!=D.bc)&(D.ab.combine(D.bc,min)==D.left)&(D.ab.combine(D.bc,max)==D.right)
D['notice']=D['diff']>0
D['hitChange']=D.hitdiff>0
D['win']=D.one>D.cutOne
D['loss']=D.one<D.cutOne
D['count']=1
A=D[D.strong]
Z=D[D.target>0]
def save(x,name):
    x.round(7).to_csv(name+'.csv')
tab=T.groupby(K).sum().drop(columns='song')
tab=tab.join(D.groupby(K).later.sum()).join(A.groupby(K)[['order','lostRev','lostJoin','pivotSwitch','dual','samePair']].sum())
tab['songs']=A.groupby(K).song.nunique()
save(tab,'total')
print(tab.to_string())
print('no online',sum(Z.baseN==0))
print(A[(A.rate==4)&A.dual&A.lostRev].head(4).iloc[:,:23].to_string(index=False))
coverage=[]
for tag,sel in [('all',D.strong),('prior',D.strong&D.dual),('switch',D.strong&D.pivotSwitch),('order',D.strong&D.order),('pair',D.strong&D.samePair),('weak',~D.strong)]:
    z=D[sel&(D.target>0)].copy()
    z['tag']=tag
    coverage.append(z)
Z=pd.concat(coverage)
cols=['count','notice','hitChange','H','J','eq','cutEq','one','cutOne','base','win','loss']
B=Z.groupby(['tag']+K)[cols].sum()
save(B,'budget')
print(B.loc['all'].round(3).to_string())
Q=Z.groupby(['tag']+Y+['target'])[cols[1:]].mean().reset_index()
Q['observations']=1
U=Q.groupby(['tag']+K)[['observations']+cols[1:]].sum()
save(U,'targets')
print(U.loc['all'].round(3).to_string())
V=Q.groupby(['tag']+Y)[['observations']+cols[1:]].sum()
save(V,'songs')
A=A.copy()
A['restore1']=A.restore>0
A['sameG_loss']=A.equalG.eq(1)&A.noRevWrite.eq(1)
A['sameG_switch']=A.equalG.eq(1)&A.pivotSwitch
A['rawLoss']=A.both&A.sameG_loss
A['rawRestore']=A.both&A.restore1
A['rawOrderRestore']=A.rawRestore&A.noRevWrite.eq(1)
A['rawNovel2']=A.both&(A.new2>0)
P=A.groupby(K)[['both','equalG','noRevWrite','sameG_loss','sameG_switch','rawLoss','restore1','rawRestore','rawOrderRestore']].sum()
print(P.to_string())
save(P,'controls')
print(A[(A.rate==4)&(A.baseN==0)].groupby(K).size())
keep=A[(A.rate==4)&(A.rawOrderRestore|A.rawLoss|A.sameG_switch|A.restore1)]
keep.to_csv('witness.csv',index=False)
Z0=Z[(Z.tag=='all')&(Z.baseN>0)&(Z.N>0)&(Z.M>0)]
R=Z0.groupby(Y+['target'])[cols[1:]].mean().reset_index()
R['targets']=1
E=R.groupby(K)[['targets','one','cutOne','base','eq','cutEq']].sum()
print(E.round(3));save(E,'common')
v=A[(A.hitdiff>0)&(A.target>0)]
v.to_csv('hit.csv',index=False)
print('double',v[v.chain>0].groupby(K).size())
