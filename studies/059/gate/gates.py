import json,csv
from pathlib import Path
with open('gate.csv','w') as f:
    w=csv.writer(f,lineterminator='\n')
    w.writerow(['clock','arm','signal','checks','growth_B_per_obs','life'])
    for clock in sorted(int(p.name) for p in Path("tmp").iterdir() if p.is_dir()):
        for arm in ('pin','cueConfirm','missConfirm','absentConfirm'):
            for signal in ('ON','OFF'):
                with open(f'tmp/{clock}/{arm}{signal}.json') as j:data=json.load(j)
                assert data.pop('ok') and len(data)==9 and all(v['ok'] for v in data.values())
                assert 'grows by 0 bytes' in data['memory']['what']
                w.writerow([clock,arm,signal,9,0,data['life']['what']])
