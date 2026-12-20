from pathlib import Path
import csv

for rate in (4,8,0):
    path = Path(__file__).with_name(f'effects-{rate}.csv')
    rows = list(csv.DictReader(path.open()))
    print('rate',rate)
    for key in ('first','direct_first','lost','direct_lost','stored'):
        pairs = {(r['song'],r['tick'],r['x'],r['y']) for r in rows if int(r[key])}
        both = sorted((s,t,x,y) for s,t,x,y in pairs if x<y and (s,t,y,x) in pairs)
        print(key, 'directed',len(pairs),'snapshots',len({p[:2] for p in pairs}),
              'mutual',len(both),'snapshots',len({p[:2] for p in both}),
              'songs',len({p[0] for p in both}),both[:3])
    print('survival',[(r['song'],r['x'],r['y'],r['independent_after']) for r in rows if int(r['lost'])])
