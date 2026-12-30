import pandas as pd
t,a,r=[pd.read_csv(k+'.csv') for k in ['test','audit','reverse']]
assert (len(t),len(a),len(r))==(1296,3024,3024)
def oldcheck(new,name):
    old=pd.read_csv('tmp/prior.csv' if name=='audit' else '../074/'+name+'.csv').query('rule==4').copy()
    old['rule']=0
    f=new.query('rule==0')
    if name!='runs':f=f.query('world<5')
    if name=='audit': f=f.query('slots==9')
    cols=[k for k in old if k in new]
    pd.testing.assert_frame_equal(old[cols].reset_index(drop=True),f[cols].reset_index(drop=True))
oldcheck(t,'runs')
oldcheck(a,'audit')
oldcheck(r,'reverse')
assert not a.damage.any() and (a.firmParent==a.protectedParent).all()
assert not r.query('world==2 and arm==2 and rule in [1,2]').finalDirect.any()
assert a.query('world==0 and slots==9 and rule==1 and arm==1').tailMistakes.sum()==0
assert not a.query('world<=5 and rule in [1,2]').finalPairs.any()
t.groupby(['scene','rule','arm'])[['matched','strong','exact','wNeed','full','keptSlots','freed','cut']].sum().to_csv('regression.csv')
d=a.query('arm==1').groupby(['world','slots','rule']).sum().drop(columns=['seed','arm'])
d['both']=a.groupby(['world','slots','rule','seed']).last4.min().groupby(level=[0,1,2]).sum()
d.loc[d.index.get_level_values('slots')==37,['tailChanges','tailMistakes']]=-1
d.to_csv('summary.csv')
print('OK')
