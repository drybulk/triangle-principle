import csv
from collections import Counter
def read(f):
    with open(f) as src:return list(csv.DictReader(src))
def write(f,rows):
    with open(f,'w') as dst:
        out=csv.DictWriter(dst,fieldnames=list(rows[0]),lineterminator='\n')
        out.writeheader();out.writerows(rows)
def key(r):return r['arm'],r['seed'],r['t']
rows=read('all.csv')
prior={key(r):r['previous'] for r in read('prior.csv')}
assert len(rows)==44*13*3 and len(prior)==44
obs=[r for r in rows if r['prior']==prior[key(r)]]
assert len(obs)==132
write('observed.csv',obs)
results=[]
for records,which in ((obs,'actual'),(rows,'sensitivity')):
    for m in ('0','1','2'):
        g=[r for r in records if r['input']=='1' and r['multi']==m]
        summary={'scope':which,'multi':m,'visible':len(g)}
        for k in ('WH','WaH','PH','GH','FH','readT','actT'):
            v=[int(r[k]) for r in g if int(r[k])>=0]
            summary['n_'+k]=len(v)
            summary['first_'+k]=min(v,default=-1)
        summary['both_all_tied']=sum(r['ties_present']==r['ties_removed']=='4' for r in g)
        for k in ('context_paths','context_votes','context_act'):
            summary[k]=sum(int(r[k])>0 for r in g)
        results.append(summary)
        print(summary)
        print('mergeH',Counter(r['mergeH'] for r in g))
        if which=='actual':
            for r in g:
                if int(r['readT'])>=0 or int(r['context_votes']):print(','.join(r.values()))
for r in rows:
    if r['input']=='0':assert r['mergeH']=='0'
    assert r['readT']!='0'
    if int(r['readT'])>=0:assert 1<=int(r['WH'])<=int(r['WaH'])<=int(r['PH'])<=2*int(r['readT'])
write('summary.csv',results)
