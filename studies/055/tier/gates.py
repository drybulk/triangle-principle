import json,csv
with open('gate.csv','w') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(['arm','signal','checks','growth_B_per_obs','life'])
    for a in ('pin','cueConfirm','missConfirm','absentConfirm'):
        for k in ('ON','OFF'):
            with open(a+k+'.json') as j:data=json.load(j)
            assert data.pop('ok') and len(data)==9 and all(v['ok'] for v in data.values())
            assert 'grows by 0 bytes' in data['memory']['what']
            w.writerow([a,k,9,0,data['life']['what']])
