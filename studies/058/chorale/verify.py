"""Verify the archived 57 rows and paired budget checks."""
import csv
from pathlib import Path


def load(path):
    with path.open() as f:
        return {(r['song'],r['lap'],r['arm']):r for r in csv.DictReader(f)}


songs=load(Path('songs.csv'))
for f,n in [('chorale.csv',63),('songs.csv',1260)]:
    rows=load(Path(f))
    ref=load(Path('../../057/chorale')/f)
    common=rows.keys() & ref.keys()
    assert len(common)==n and len(rows)==41*n//21
    for key in common:
        assert all(rows[key][k]==v for k,v in ref[key].items()),key
    print(f,len(common),'records match study 057')
    for (song,lap,arm),x in rows.items():
        for p in ('pin','ttl','wall','vs'):
            assert sum(int(x[p+c]) for c in 'WTL')==(60 if song=='0' else 1)
        base=rows[song,lap,arm.removesuffix('Stop').removesuffix('Local').removesuffix('Dst').removesuffix('Src').removesuffix('Either').removesuffix('Any')]
        assert int(x['n'])-int(base['n'])==int(x['gain'])-int(x['lost'])
        assert int(x['h'])-int(base['h'])==int(x['gainHit'])-int(x['lostHit'])
        assert 0<=int(x['eventFull'])<=int(x['fullTicks'])
        if arm.endswith(('Stop','Local')):
            assert int(x['silentFresh'])==int(x['silentChanged'])==0
        if song=='0':
            assert x['events']=='4381' and x['ticks']=='11638'
            if arm.endswith('Local'):
                assert int(x['maskedFresh'])>0 and int(x['maskedF'])>0
            if lap=='3':
                fullSongs=sum(int(songs[str(s),lap,arm]['fullTicks'])>0 for s in range(1,61))
                print(arm,*(x[k] for k in 'one densityG fullTicks eventDensity eventFull eventActive silentFresh silentChanged wallW wallT wallL vsW vsT vsL maskedFresh maskedF maskedDown'.split()),fullSongs)
    if f=='songs.csv':
        with open('paired.csv','w') as out:
            fields='song arm one n h fullTicks eventFull wallEq wallRef vsEq vsRef'.split()
            w=csv.DictWriter(out,fieldnames=fields,extrasaction='ignore',lineterminator='\n')
            w.writeheader()
            for key,row in rows.items():
                if key not in ref:w.writerow(row)
