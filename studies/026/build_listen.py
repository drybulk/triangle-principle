"""Embed the measured triangle witnesses from Bach chorale 11. No browser input."""
import json
from pathlib import Path
from reference26 import SONGS, play, step


def frames():
    song = next(x for x in SONGS if x['id'] == 11)
    age, active = {}, set()
    for end, _, incoming in play(song, 8):
        age, active, _ = step(age, active, incoming, 6, 3, 'active', 'ignite')
    assert end == 872
    data = []
    seen = {}
    tick = end
    while (key := (frozenset(age.items()), frozenset(active))) not in seen:
        seen[key] = len(data)
        tick += 1
        g, f, w = step(age, active, (), 6, 3, 'active', 'ignite')
        new = g.keys()-age.keys()
        lit = f-{(x,z) for x,y,z in w}
        assert lit == ({(y,z) for x,y,z in w if (x,z) in new} - active -
                       {(x,z) for x,y,z in w})
        data.append(dict(t=tick, g=sorted(age), f=sorted(active), w=sorted(w),
                         born=sorted(new), lit=sorted(lit), nextG=len(g), nextF=len(f)))
        age, active = g, f
    loop = seen[key]
    assert loop == 8 and len(data) == 11
    assert [len(x['w']) for x in data[loop:]] == [190,84,248]
    assert len({tuple(x['g']) for x in data[loop:]}) == 1
    assert data[4]['lit']==[('GG','C')]
    assert max(x['t'] for x in data if x['born'])==878
    assert max(x['t'] for x in data if x['lit'])==877
    return data


if __name__ == '__main__':
    p=Path(__file__).with_name('listen-026.html')
    html=p.read_text(encoding='utf8')
    tag='<script id="frames" type="application/json">'
    start=html.index(tag)+len(tag)
    end=html.index('</script>',start)
    p.write_text(html[:start]+json.dumps(frames(),separators=(',',':'))+html[end:],encoding='utf8')
