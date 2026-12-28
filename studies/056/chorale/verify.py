"""Recheck the complete published 052 baselines and the matched-budget splits."""
import csv
from pathlib import Path


def load(path):
    with path.open() as f:
        return {(r['song'],r['lap'],r['arm']):r for r in csv.DictReader(f)}


for local,prior,n in [('chorale.csv','chorale.csv',15),('songs.csv','chorale_songs.csv',300)]:
    rows=load(Path(local))
    ref=load(Path('../../052')/prior)
    common=rows.keys() & ref.keys()
    assert len(common)==n
    for key in common:
        assert all(rows[key][k]==v for k,v in ref[key].items()),key
    for x in rows.values():
        assert 0<=int(x['extraTicks'])<=int(x['extra'])<=int(x['D2C'])
        assert int(x['extraTicks'])<int(x['ticks'])
        for p in ('pin','ttl','sole','multi'):
            assert sum(int(x[p+c]) for c in 'WTL')==(60 if x['song']=='0' else 1)
    print(local,len(common),'baseline records match study 052')
    # Baseline columns and added/lost sets are scored on identical candidate rows.
    for (song,lap,arm),x in rows.items():
        if not arm.endswith(('Multi','Both')): continue
        base=rows[song,lap,arm.removesuffix('Multi').removesuffix('Both')]
        assert int(x['n'])-int(base['n'])==int(x['gain'])-int(x['lost'])
        assert int(x['h'])-int(base['h'])==int(x['gainHit'])-int(x['lostHit'])
