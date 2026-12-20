"""Study 29. BWV 848. See ../028/PERFORMANCE.md for license and source."""
from collections import defaultdict,Counter
from pathlib import Path
from itertools import groupby,product
import csv,json

HERE=Path(__file__).resolve().parent
HZ=768
with open(HERE.parent/'028/notes.csv') as f:
    notes=[(round(float(a)*HZ),round(float(b)*HZ),int(p),int(v)) for a,b,p,v in list(csv.reader(f))[1:]]
pitches=sorted(set(n[2] for n in notes))
seq={}
prev=set()
for t,group in groupby(notes,key=lambda n:n[0]):
    now={n[2] for n in group}
    seq[t]={(a,b) for a,b in product(prev,now) if a!=b}
    prev=now

def delay(e,clock):
    if clock=='float28':return .125
    if clock=='fixed':return 96
    a,b=e
    x=pitches.index(a)*len(pitches)+pitches.index(b)+100003
    x=((x^(x>>16))*0x7feb352d)&0xffffffff
    x=((x^(x>>15))*0x846ca68b)&0xffffffff
    return 120 if x>>31 else 72

def run(mode,clock,stop=max(seq)+HZ*3):
    g={};pending=defaultdict(dict);agenda=defaultdict(dict)
    expiry=defaultdict(set)
    idle_out=defaultdict(set);idle_in=defaultdict(set)
    delays={(a,b):delay((a,b),clock) for a in pitches for b in pitches}
    # Due times are in original MIDI ticks. Multiple simultaneous alarms remain
    # distinct via exact integer counts because protect and XOR test membership.
    stats=Counter()
    queue=0
    rows=[]
    def float_times():
        times=iter(observations)
        ext=next(times)
        while True:
            now=min(ext,min(agenda,default=float('inf')),min(expiry,default=float('inf')))
            if now>stop/HZ:break
            yield now
            if ext==now:ext=next(times,float('inf'))
    observations=seq
    ttl=384
    if clock=='float28':
        observations={round(t/HZ,9):v for t,v in seq.items()}
        ttl=.5
    for t in (float_times() if clock=='float28' else range(stop+1)):
        due=agenda.pop(t,{})
        ext=observations.get(t,set())
        if due or ext:
            cand=defaultdict(int)
            parents=defaultdict(set)
            used=set()
            tri=0
            for e,v in due.items():
                a,b=e
                for c in idle_out[b]:
                    if c==a:continue
                    cand[a,c]+=v
                    used.add(e);used.add((b,c))
                    if (a,c) not in g:parents[a,c].add(e)
                    tri+=1
                for x in idle_in[a]:
                    if x==b:continue
                    cand[x,b]+=v
                    used.add(e);used.add((x,a))
                    if (x,b) not in g:parents[x,b].add(e)
                    tri+=1
            stats['triangles']+=tri
            for e,v in due.items():
                del pending[e][t]
                queue-=v
                if not pending[e]:
                    del pending[e]
                    idle_out[e[0]].add(e[1]);idle_in[e[1]].add(e[0])
            fire={e:v for e,v in cand.items() if e not in used}
            born=sorted(r for r in parents if r in fire and r not in ext)
            for e in ext:fire[e]=fire.get(e,0)+1
            for e,v in fire.items():
                if e in g:expiry[g[e]].discard(e)
                g[e]=t+ttl
                expiry[t+ttl].add(e)
                alarms=pending[e]
                at=t+delays[e]
                if alarms:
                    stats['repeated']+=1
                    if mode=='first':continue
                    if mode=='last':
                        del agenda[next(iter(alarms))][e]
                        alarms.clear()
                        queue-=1
                else:
                    idle_out[e[0]].discard(e[1]);idle_in[e[1]].discard(e[0])
                count=v if mode=='all' else 1
                alarms[at]=count
                agenda[at][e]=count
                queue+=count
            stats['max_queue']=max(stats['max_queue'],queue)
            stats['fired']+=sum(due.values())
            if born:
                rows.append((t,born,{r:parents[r] for r in born},sorted(due)))
        for e in expiry.pop(t,()):
            del g[e]
            assert e not in pending
            idle_out[e[0]].remove(e[1]);idle_in[e[1]].remove(e[0])
        stats['max_g']=max(stats['max_g'],len(g))
    stats['g_end']=len(g)
    stats['f_end']=len(pending)
    return stats,rows

def excerpt():
    data={}
    for mode in ['first','last','all']:
        s,rows=run(mode,'fixed',15*HZ)
        data['multi' if mode=='all' else mode]=[[t/HZ,a,b] for t,edges,_,_ in rows for a,b in edges if t<15*HZ]
    (HERE/'piano.json').write_text(json.dumps(data,separators=(',',':')))
def summarize(rows,stats,mode):
    d=Counter()
    prev=None
    for t,edges,parents,due in rows:
        dst={b for a,b in edges}
        d['births']+=len(edges)
        d['pitch_onsets']+=len(dst)
        d['max_chord']=max(d['max_chord'],len(dst))
        if len(dst)>1:
            d['chords']+=1
            reach=defaultdict(set)
            for e in edges:
                for source in parents[e]:reach[source].add(e[1])
            if len(due)==1:d['single_due']+=1
            if max(map(len,reach.values()))==len(dst):d['fan_sufficient']+=1
            elif max(map(len,reach.values()))>1:d['mixed']+=1
            else:d['coincidence']+=1
        if prev is not None:
            d['within_30ms']+=int(t-prev < .03*HZ)
            d['within_160ms']+=int(t-prev < .16*HZ)
        prev=t
    assert d['chords']==d['fan_sufficient']+d['mixed']+d['coincidence']
    fields='births pitch_onsets max_chord chords single_due fan_sufficient mixed coincidence within_30ms within_160ms'.split()
    return {'mode':mode,'times':len(rows),**{k:d[k] for k in fields},**stats}

def check28(rows):
    html=(HERE.parent/'028/listen-028.html').read_text()
    data=json.loads(html.split('id="data" type="application/json">')[1].split('</script>')[0])[1]
    track=data['tracks'][1]
    ref=Counter()
    for t,p,_,v in track:ref[round(t*HZ),p]+=round(v*v)
    observed=Counter((t,b) for t,edges,_,_ in rows for a,b in edges)
    _,replica=run('first','float28')
    old=Counter((float(format(t*8,".16g"))/8,b) for t,edges,_,_ in replica for a,b in edges)
    target=Counter()
    for t,p,_,v in track:target[t,p]+=round(v*v)
    print('floating replay:',len(replica),sum(old.values()),sum((target-old).values()))
    assert old==target and len(replica)==797 and len({t for t,p in old})==794
    assert len(rows)==793 and sum((ref-observed).values())==1033
    print('28 original MIDI tick/pitch count difference:',sum((ref-observed).values()),sum((observed-ref).values()))
    print('first different tick', min((ref-observed)|(observed-ref)))

if __name__=='__main__':
    import sys
    if 'audio' in sys.argv:excerpt()
    else:
        modes=sys.argv[1:] or ['first','last','all']
        with (HERE/('piano'+''.join(sys.argv[1:])+'.csv')).open('w') as f:
            for i,mode in enumerate(modes):
                stats,rows=run(mode,'fixed')
                result=summarize(rows,stats,mode)
                if mode=='first':check28(rows)
                if i==0:
                    w=csv.DictWriter(f,fieldnames=list(result),lineterminator='\n')
                    w.writeheader()
                w.writerow(result)
                print(result,flush=True);f.flush()
