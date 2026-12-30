import pandas as p
d=p.read_csv('mixed.csv')
r=d.groupby(['scene','gate','legacy','refute','arm'])
x=r['exact both hold cut old down free wCases wHit wDirect wEssential wFlip correctFlip wFP full born pass evict denied errors refuted released'.split()].sum()
x['peak']=r.peak.max()
x.to_csv('summary.csv')
