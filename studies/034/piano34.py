from pathlib import Path
import csv,subprocess,random,sys
H=Path(__file__).resolve().parent
sys.path.insert(0,str(H.parent/'032'))
from piano32 import seq,p
keys=sorted(t for t in seq if seq[t])
assert seq[keys[0]]=={(49,77)}
def pack(v):
    rows=[(t-min(seq)+1,p.pitches.index(a),p.pitches.index(b)) for t,group in zip(keys,v) for a,b in sorted(group)]
    return [len(rows)]+[x for r in rows for x in r]
score=[seq[t] for t in keys]
shuf=score.copy();tail=shuf[1:];random.Random(34).shuffle(tail);shuf[1:]=tail
data=[max(seq)-min(seq)+1,keys[0]-min(seq)+1,p.pitches.index(49),p.pitches.index(77),*pack(score),*pack(shuf)]
subprocess.run(['g++','-O3','-march=native','-std=c++17',str(H/'piano34.cpp'),'-o','/tmp/piano34'],check=True)
with open(H/'piano34.csv','w') as f:
    subprocess.run(['/tmp/piano34'],input=' '.join(map(str,data)),text=True,stdout=f,check=True)
for r in csv.DictReader(open(H/'piano34.csv')):
    assert int(r['truth'])==819 and int(r['ticks'])==801
    assert int(r['misscopy'])==0
    print(r['history'],r['model'],r['read'],r['hit'],r['pred'],round(100*int(r['hit'])/max(1,int(r['pred'])),4),r['perm_expected'],r['firsthit'],r['internal'])
rows=list(csv.DictReader(open(H/'piano34.csv')))
assert len(rows)==36
for r in rows:
    base=next(x for x in rows if x['history']==r['history'] and x['model']=='copy' and x['read']==r['read'])
    assert int(r['hit'])-int(base['hit'])==int(r['exhit'])
    assert int(r['pred'])-int(base['pred'])==int(r['extra'])
    if (r['history'],r['model'])==('cold','flat'):
        ref=next(csv.DictReader(open(H.parent/'030/piano30.csv')))
        assert int(r['internal'])==int(ref['births'])-int(ref['tail_births'])
