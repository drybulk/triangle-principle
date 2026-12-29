import pandas as p
d=p.read_csv('mixed.csv')
r=d.groupby(['scene','gate','local','arm'])
x=r['exact both hold cut old down free wCases wHit wDirect wEssential wFlip wFP full born pass'.split()].sum()
x['peak']=r.peak.max()
x.to_csv('summary.csv')
