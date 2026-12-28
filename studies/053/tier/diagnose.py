"""Observer only. Check control identities and distinguish actual from replayed moves."""
import csv,json
from pathlib import Path
from collections import Counter
from score import ARMS,SEEDS,write

def scan(a,s,trial):
    path=Path(f'raw/{a}-{s}.csv')
    rows=list(csv.DictReader(path.open()))
    assert len(rows)==36000
    def total(k):return sum(int(r[k]) for r in rows)
    assert total('useKey')==total('bendKey')==0
    assert all(float(r['move'])==.5 for r in rows)
    assert not any(int(r['held']) for r in rows)
    if a!='random':
        assert all(total('drop' if k=='down' else k)==int(trial[k]) for k in ('up','down','confirm'))
    heard=set()
    speed=set()
    ih=iv=0
    last_h=last_v=None
    for line in path.with_suffix('.txt').open():
        h,v,*counts=map(int,line.split())
        heard.add(h);speed.add(v)
        ih+=int(last_h is not None and h!=last_h)
        iv+=int(last_v is not None and v!=last_v)
        last_h,last_v=h,v
    if a!='random':assert ih+iv==total('I')
    choices=Counter(float(r['turn']) for r in rows)
    return dict(arm=a,seed=s,heard_symbols=len(heard),speed_symbols=len(speed),
                hearing_edges=ih,speed_edges=iv,up=total('up'),down=total('drop'),
                confirm=total('confirm'),maxC=max(int(r['C']) for r in rows),
                endC=rows[-1]['C'],endL=rows[-1]['L'],endG=rows[-1]['G'],
                maxG=max(int(r['G']) for r in rows),meanF=round(total('F')/36000,4),
                right=choices[-.5],straight=choices[0],left=choices[.5],
                events_nonzero_signal=sum(float(r['signal'])!=0 for r in rows),
                awake=sum(not r['sleep'] for r in rows))

def main():
    controls=[r for r in csv.DictReader(open('controls.csv')) if int(r['ticks'])==36000]
    assert len(controls)==60
    reports=[]; effects=[]
    for a in ARMS:
        for s in SEEDS:
            subset=[r for r in controls if r['source']==a and int(r['seed'])==s]
            own=next((r for r in subset if r['arm']==a),None)
            reports.append(scan(a,s,own))
        if a=='random':continue
        for shared in (False,True):
            pop=[r for r in controls if r['arm']==a and (shared or r['source']==a)]
            totals={k:sum(int(r[k]) for r in pop) for k in ('up','down','confirm','noUpDown','GdiffPin','FdiffPin','motorDiffPin','aliasPin','GdiffCue','motorDiffCue','muteSound','muteSpeed')}
            assert totals['FdiffPin']==totals['motorDiffPin']+totals['aliasPin']
            effects.append(dict(arm=a,source='all' if shared else 'own',ticks=len(pop)*36000,**totals))
    write('observed.csv',reports)
    write('effects.csv',effects)
    write('gate.csv',[dict(arm=a,**{k:v['what'] for k,v in json.load(open(a[0].upper()+a[1:]+'.json')).items() if k!='ok'}) for a in ARMS if a!='random'])
if __name__=='__main__':main()
