"""Consistency checks on the recorded interventions."""
from pathlib import Path
import csv
here=Path(__file__).resolve().parent
def rows(name):
    with open(here/(name+'.csv')) as f:return list(csv.DictReader(f))
for r in rows('cuts15'):
    assert int(r['entry_G'])*int(r['exit'])==int(r['new_GF'])==int(r['W_GEF'])
a,b=[r for r in rows('subsets') if r['chosen'] in ('B d','B e')]
assert (a['new_diff'],b['new_diff'])==('1','0')
assert all(int(r['diff_W'])>0 for r in rows('tower') if r['t']=='67')
x,y,z=rows('long')
assert int(x['base_period'])==int(y['base_period'])==2590 and y['all_period']=='7770'
assert int(z['base_last128'])>0 and int(z['entry'])==-1
for file,total,count,fork in [('higher',114,7,1),('higher_xy',338,0,0)]:
    data=rows(file)
    assert len(data)==total and sum(int(r['changed_refresh']) for r in data)==count
    assert sum(int(r['first_new'])>0 for r in data)==fork
assert sum(int(r['sole_births']) for r in rows('novel'))==2
for r,t in zip(rows('novel_forks'),[7927,-1,10386,10383],strict=True):
    assert r['previously_seen']=='1' and int(r['birth'])==t
print('Checks passed')
