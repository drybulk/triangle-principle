import pandas as pd
a=pd.read_csv('runs.csv')
b=pd.read_csv('experience.csv')
c=pd.read_csv('audit.csv')
d=pd.read_csv('reverse.csv')
for table,file in [(a,'runs'),(b,'experience')]:
    old=pd.read_csv('../073/'+file+'.csv')
    if 'rule' not in old: old.insert(0,'rule',0)
    pd.testing.assert_frame_equal(table.query('rule==0').reset_index(drop=True),old.query('slots==9 and rule==0').reset_index(drop=True))
assert len(a)==1944 and len(b)==864 and len(c)==1440 and len(d)==1440
assert a.query('rule==7 and arm==1').eval("matched*strong").sum()==72
assert a.query('rule==7 and arm==2').keptSlots.sum()==6912
assert a.query('rule==7 and arm==1 and scene>0').wNeed.sum()==1536
assert b.query('vary==1').groupby(['rule','seed']).last4.min().groupby('rule').sum().tolist()==[6,10,23,24,6,10,23,24,0]
for w in [0,1]:
    left=c.query('world==@w').sort_values(['rule','seed','arm'])
    right=b.query('vary==@w and rule in [0,1,2,3,7,8]').sort_values(['rule','seed','arm'])
    assert (left[['all64','last4']].values==right[['all64','last4']].values).all()
assert c.query('world==0 and rule==7 and arm==1').pairByShrink.sum()==48
assert d.query('arm==2').wasRejected.min()==1
assert d.query('arm==2 and rule==7').groupby('world').finalDirect.sum().tolist()==[24,24,0,0,24]
a['joint']=a.matched*a.strong
a.groupby(['scene','rule','arm'])[['matched','strong','joint','exact','wNeed','full','cut','keptSlots','freed','exactPair']].sum().to_csv('summary.csv')
print('OK')
