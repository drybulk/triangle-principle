import sys,csv,json,subprocess
from fractions import Fraction
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
from importlib import import_module
from itertools import groupby,product
from collections import Counter
HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parents[1]))
from score import play,SONGS,STARTS
midi=import_module('studies.027.build_breathing').midi
closure=import_module('studies.025.reference25').closure_size
exe='/tmp/clock28'

def bach(i,rate=4):
    s=next(s for s in SONGS if s['id']==i)
    names=sorted(set(sum(s['seq'],[]))-{'rest'})
    seq={t:edges for t,row,edges in play(s,rate) if row}
    return names,seq

def packet(names,seq,*args):
    idx={p:i for i,p in enumerate(names)}
    rows=[' '.join(map(str,[args[0],len(names),*args[1:],len(seq)]))]
    for t,edges in seq.items():
        rows.append(f'{t} {len(edges)} '+' '.join(f'{idx[a]} {idx[b]}' for a,b in sorted(edges)))
    return '\n'.join(rows)+'\n'

def trial(i):
    data=''
    for rule,protect,k,rate in [(3,1,8,4),(3,0,8,4),(5,0,8,4)]+([(3,0,6,8)] if i==55 else []):
        names,seq=bach(i,rate)
        tc=closure(set.union(*seq.values()))
        for name in ['sync','shared','jitter','exp','local']:
            for seed in range(1,2 if name=='sync' else 4):
                data+=packet(names,seq,i,rule,k,protect,name,seed,128)
        if i==1 and protect:
            for name in ['sync','shared','jitter','exp','local']:
                data+=packet(names,seq,i,rule,k,protect,name,1,7000)
    lines=subprocess.check_output([exe],input=data,text=True).splitlines()
    return [l+','+str(tc) for l in lines]

def audio():
    result=[]
    for i in [1,0]:
        if i:
            names,seq=bach(i)
            s=next(s for s in SONGS if s['id']==i)
            starts=[float(Fraction(t))/2 for t in STARTS[str(i)]]
            notes=[]
            for voice in zip(*s['seq']):
                j=0
                for p,g in groupby(voice):
                    a=j;j+=len(list(g))
                    if p!='rest':notes.append([starts[a],starts[j] if j<len(starts) else starts[-1]+.5,midi(p),64])
            title='바흐 코랄 01'
            pitches=list(map(midi,names))
        else:
            notes=[[float(a),float(b),int(p),int(v)] for a,b,p,v in list(csv.reader(open(HERE/'notes.csv')))[1:]]
            names=pitches=sorted(set(n[2] for n in notes))
            seq={};prev=set()
            for t,g in groupby(notes,key=lambda x:x[0]):
                now={n[2] for n in g}
                seq[t*8]={(a,b) for a,b in product(prev,now) if a!=b}
                prev=now
            title='BWV 848 · Denisova06M'
        end=max(seq)/8
        runs={}
        for mode,clock in [('sync','sync'),('async','exp')]:
            raw=subprocess.check_output([exe,'audio'],text=True,input=packet(names,seq,i,3,8 if i else 4,1,clock,1,24))
            runs[mode]=[[float(t)/8,pitches[int(a)],pitches[int(b)]] for t,a,b in map(str.split,raw.splitlines())]
            print(i,mode,len(runs[mode]),len(set(t for t,a,b in runs[mode])),sum(t>end for t,a,b in runs[mode]))
        result.append(dict(id='bach' if i else 'piano',title=title,notes=notes,end=end,duration=end+3.25,runs=runs))
    (HERE/'audio28.json').write_text(json.dumps(result,ensure_ascii=False))
if __name__=='__main__':
    if 'audio' in sys.argv:audio()
    else:
        with ThreadPoolExecutor(6) as pool,open(HERE/'results.csv','w') as f:
            print('song,rule,k,protect,clock,seed,horizon,g,f,peak,births,conflicts,triangles,batches,death,period,span,wperiod,freeze,tc',file=f)
            for lines in pool.map(trial,range(1,61)):print(*lines,sep='\n',file=f,flush=True)
