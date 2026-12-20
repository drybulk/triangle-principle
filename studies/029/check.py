from study import *
import csv
def rows(p):
    with open(here/p) as f:return list(csv.DictReader(f))
orig=rows('../028/results.csv')
current=rows('results.csv')
jobs=''
for x in current:
    assert int(x['g'])==int(x['g0'])+int(x['births'])-int(x['expires'])
    if x['pre']!='0':continue
    if x['policy']=='0' and (x['song']=='19' or x['seed']=='1'):
        y,=[d for d in orig if all(d[k]==x[k] for k in ['song','clock','seed']) and d['rule']==('5' if x['song']=='19' else '3') and int(d['horizon'])*4==int(x['horizon']) and d['protect']==str(int(x['song']=='1'))]
        assert all(x[k]==y[k] for k in ['g','f','peak','births','triangles'])
    if x['policy']=='2':
        jobs+=case(int(x['song']),int(x['seed']),clock=x['clock'],duration=int(x['horizon'])//4)
assert len(current)==27
for d in rows('reset.csv'):
    assert int(d['minimum'])>=10**12
out=subprocess.check_output(['/tmp/compare29'],input=jobs,text=True)
(here/'compare.csv').write_text('song,clock,seed,horizon,births,high_censored,reduced_high\n'+out)
