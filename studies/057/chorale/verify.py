"""Check published study 052 baselines and the matched-budget partitions."""
import csv
from pathlib import Path


def load(path):
    with path.open() as f:
        return {(r['song'],r['lap'],r['arm']):r for r in csv.DictReader(f)}


for local,prior,n in [('chorale.csv','chorale.csv',15),('songs.csv','chorale_songs.csv',300)]:
    rows=load(Path(local))
    ref=load(Path('../../052')/prior)
    common=rows.keys() & ref.keys()
    assert len(common)==n and len(rows)==21*n//5
    for key in common:
        assert all(rows[key][k]==v for k,v in ref[key].items()),key
    print(local,len(common),'baseline records match study 052')
    for (song,lap,arm),x in rows.items():
        for p in ('pin','ttl','wall'):
            assert sum(int(x[p+c]) for c in 'WTL')==(60 if song=='0' else 1)
        base=rows[song,lap,arm.removesuffix('Dst').removesuffix('Src').removesuffix('Either').removesuffix('Any')]
        assert int(x['n'])-int(base['n'])==int(x['gain'])-int(x['lost'])
        assert int(x['h'])-int(base['h'])==int(x['gainHit'])-int(x['lostHit'])
        if x is base:assert int(x['held'])==0
        elif song=='0':
            assert 0<int(x['heldTicks'])<=int(x['ticks'])
            assert 0<int(x['decTicks'])<int(x['ticks'])
            assert 0<int(x['expire'])<=int(x['dec'])
