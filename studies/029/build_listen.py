"""Embed the first 15 seconds from piano.py and the matching performance excerpt."""
import csv
import json
from collections import Counter
from math import sqrt
from pathlib import Path

HERE = Path(__file__).resolve().parent
HZ = 768
events = json.loads((HERE / 'piano.json').read_text())
with (HERE.parent / '028/notes.csv').open() as f:
    score = [(round(float(t)*HZ), round(float(end)*HZ), int(p), int(v))
             for t,end,p,v in list(csv.reader(f))[1:]]


def scene(start, stop, title, hint):
    """Clip by onset in original MIDI ticks. Leave output times unquantized."""
    a,b = start*HZ,stop*HZ
    groups = [Counter((round(t*HZ), pitch) for t,_,pitch in events[key]
                      if a <= round(t*HZ) < b) for key in ('first','last','multi')]
    common = set.intersection(*map(set,groups))
    tracks = [[[(s-a)/HZ, p, (min(end,b)-s)/HZ, sqrt(v/127), False]
               for s,end,p,v in score if a <= s < b]]
    for g in groups:
        tracks.append([[(t-a)/HZ, p, .16, sqrt(v), (t,p) not in common]
                       for (t,p),v in sorted(g.items())])
    print(title, 'pitches', [len(x) for x in tracks], 'shared', len(common))
    return dict(name=f'{start:02d}~{stop:02d}초 · {title}', begin=start,
                duration=stop-start, tracks=tracks, hint=hint)


data = [
    scene(6,11,'겹치는 소리','세 규칙의 지연은 모두 125ms입니다. 내부음 길이를 160ms에서 30ms로 바꿔 짧은 간격으로 이어진 소리와 동시에 생긴 소리를 비교해 보세요.'),
    scene(11,15,'선착의 공백','11~13초에 선착에서는 신규 추론 변이 없습니다. 이때도 실연은 이어집니다. A에서 B나 C로 전환해 같은 시각을 비교해 보세요.'),
    scene(1,6,'첫 갈림','연주가 시작되고 세 규칙이 처음 갈라지는 구간입니다. 달라진 음만 켜면 세 트랙에 공통으로 나타난 발음을 제외합니다.'),
]
path = HERE / 'listen-029.html'
html = path.read_text()
marker = 'id="data" type="application/json">'
i = html.index(marker)+len(marker)
j = html.index('</script>', i)
payload = json.dumps(data, ensure_ascii=False, separators=(',',':')).replace('<',r'\u003c')
path.write_text(html[:i]+payload+html[j:])
