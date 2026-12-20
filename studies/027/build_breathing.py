"""Embed Study 25 protect frames and Neon’s perturbation in the offline player.

Run from any directory. Source: origin/neon/study-026-breathing,
c0f0a1eb723caa324dade1b82217d6e025575f69, neon/026-breathing/breathing.py.
"""
from pathlib import Path
from importlib import import_module
from statistics import mean
import sys, csv, json, base64

HERE = Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]))
from score import SONGS, play
step = import_module('studies.025.reference25').step

def midi(p):
    s=p.rstrip('#-')
    octave=3+len(s) if s.islower() else 4-len(s)
    return 12*(octave+1)+'C D EF G A B'.index(s[0].upper())+p.count('#')-p.count('-')

def frames():
    song = next(s for s in SONGS if s['id']==1)
    names = sorted(set(sum(song['seq'],[]))-{'rest'},key=midi)
    idx = {p:i for i,p in enumerate(names)}
    def bits(edges):
        r=[0]*len(names)
        for a,b in edges:
            r[idx[a]] |= 1<<idx[b]
        return base64.b64encode(b''.join(x.to_bytes(3,'little') for x in r)).decode()
    def advance(age,f,obs=()):
        g,h,_ = step(age,f,obs,8,3,'active','protect')
        return g,h
    age,f={},set()
    for _,_,obs in play(song,4):age,f=advance(age,f,obs)
    data=[]; twin=[]; deltas=[]; birth=[]; expire=[]; count=[]
    for t in range(601):
        if t:
            prev=age
            age,f=advance(age,f)
            birth.append(len(age.keys()-prev.keys()))
            expire.append(len(prev.keys()-age.keys()))
            count.append(len(age))
        data.append(bits(age)+bits(f))
        if t < 500:continue
        if t==500:
            assert sorted(f)[0]==('B','AA')
            alt,h=age.copy(),f-{('B','AA')}
        else: alt,h=advance(alt,h)
        twin.append(bits(alt)+bits(h))
        deltas.append([len(age.keys()^alt.keys()),len(f^h),sum(age.get(e)!=alt.get(e) for e in age.keys()|alt.keys())])
    assert (min(count[:300]),max(count[:300]),max(count[:500]))==(323,418,420)
    assert [round(mean(x[:300]),1) for x in [birth,expire]]==[33.8,33.7]
    assert [t for t,(d,_,_) in enumerate(deltas[:21]) if d]==[8,9,17,18]
    joined = next(t for t,d in enumerate(deltas) if d==[0,0,0])
    assert not any(any(d) for d in deltas[joined:])
    with (HERE.parent/'025'/'results.csv').open() as f:
        row=next(x for x in csv.DictReader(f) if [x[s] for s in ['song','rate','k','rule','mode','feedback']]==['1','4','8','3','active','protect'])
    assert (row['onset'],row['gmax'])==('6789','0')
    print('Rejoined at',500+joined,'ΔG, ΔF, Δages',deltas[:joined+1])
    return dict(names=names,midi=list(map(midi,names)),data=data,twin=twin,delta=deltas,join=500+joined)

if __name__=='__main__':
    payload=json.dumps(frames(),separators=(',',':'))
    p=HERE/'listen-breathing.html'
    html=p.read_text()
    tag='<script id="frames" type="application/json">'
    i=html.index(tag)+len(tag)
    p.write_text(html[:i]+payload+html[html.index('</script>',i):])
