"""Score world runs with the fixed 054 evaluator. All counters are offline."""
import csv,hashlib,sys
from pathlib import Path
from collections import Counter,defaultdict
from statistics import mean
import numpy as np
sys.path.insert(0,'../054/tier')
import score as ev
def save(p,rows):ev.s53.write(Path.cwd()/p,rows)
def read(p):
    with open(p) as fp:return list(csv.DictReader(fp))
def load(p):
    for line in p.read_bytes().splitlines():
        yield line.rsplit(b',',1)[0]+b'\n'
def assess():
    details=[]; hashes=[];signals=[]; dynamics=[];exposures=[]
    gates={r['arm'] for r in read('gate.csv')}
    for f in sorted(Path('raw').glob('*.csv')):
        name,seed=f.stem.split('-')
        seed=int(seed)
        sig='ON' if name.endswith('ON') else 'OFF'
        arm=name[:-len(sig)]
        assert name in gates
        s=read(f)
        assert len(s)==36000
        if sig=='OFF':
            ref=read(Path('../054/tier/raw')/f'random-{seed}.csv')
            assert all(all(x[k]==y[k] for k in ('action','events','X','Y','afterE','afterSleep','use','bend')) for x,y in zip(s,ref))
            del ref
        hashes.append(dict(tape=f.stem,sha256_except_ns=hashlib.sha256(b''.join(load(f))).hexdigest()))
        for n in (12000,36000):
            part=s[:n]
            med,p99=np.percentile([int(r['ns']) for r in part],[50,99])/1e6
            details.append(dict(arm=arm,signal=sig,seed=seed,ticks=n,wrapper_version='cd40bca',senses='body hearing objects',macros=4,ticks_per_decision=1,adapter_proxy=0,check='9/9',core_bytes=2949,birth_bytes=2993,first_bytes=3130,end_bytes=3130,growth_per_obs=0,ms_median=med,ms_p99=p99,maxG=max(int(r['G']) for r in part),meanG=mean(int(r['G']) for r in part),**ev.score(part)))
        cnt=Counter();seen=False
        for t,r in enumerate(s):
            k=int(r['action']);tie=int(r['tie'])+1; nt=int(r['ties']);food=bool(r['food'])
            visible=not r['sleep'] and (r['use'] in ('eat','pick') or r['bend'] in ('eat','pick'))
            cnt['ties4']+=nt==4;cnt['unique']+=nt==1;cnt['changes']+=k!=tie
            cnt['eat']+=food;cnt['eat4tie']+=food and nt==4;cnt['eatUnique']+=food and nt==1
            cnt['eatFlip']+=food and k!=tie;cnt['use']+=k==4
            if visible:
                exposures.append(dict(arm=name,seed=seed,t=t,action=k,tie=tie,ties=nt,food=int(food),prior=int(seen),pos=r['pos'],neg=r['neg'],nextSig=s[t+1]['sig'],nextUp=s[t+1]['prom']))
                cnt['opp']+=1;cnt['postOpp']+=seen;cnt['oppFlip']+=k!=tie
            up=int(r['prom']);available=int(r['C45']) and not int(r['F45'])
            assert not up or (float(r['sig'])>0 and int(r['mask'])&32)
            cnt['C45up']+=bool(up&8);cnt['otherUp']+=(up&7).bit_count()
            cnt['C45drop']+=bool(int(r['dem'])&8)
            cnt['C45ticks']+=int(r['C45']);cnt['available']+=available
            cnt['pivotal']+=available and int(r['noC'])!=k
            cnt['afterC']+=bool(food and available and int(r['noC'])!=k)
            if float(r['sig'])>0:
                q=s[t-1]
                assert q['food'] and q['action']=='4' and r['F04']=='1'
                typ=('new11' if q['old']=='0' else 'old11') if int(r['Fpre']) else ('10' if int(r['Gpre']) else 'missing')
                cnt[typ]+=1;cnt['positive']+=1
                signals.append(dict(arm=name,seed=seed,t=t,repeat=int(seen),block=typ,credit=up,previousTies=q['ties'],previousTie=int(q['tie'])+1))
                seen=True
            cnt['negative']+=float(r['sig'])<0
        keys='ties4 unique changes use opp postOpp oppFlip eat eat4tie eatUnique eatFlip positive negative missing new11 old11 10 C45up otherUp C45drop C45ticks available pivotal afterC'.split()
        dynamics.append(dict(arm=name,seed=seed,**{k:cnt[k] for k in keys}))
    assert len(dynamics)==42
    save('hashes.csv',hashes);save('score.csv',details);save('dynamics.csv',dynamics)
    save('signals.csv',signals);save('exposures.csv',exposures)
    pooled=[];combined=[]
    for sig in ('ON','OFF'):
        subset=[r for r in details if r['signal']==sig]
        ev.s53.ARMS=sorted(set(r['arm'] for r in subset))
        pooled.extend(dict(signal=sig,**r) for r in ev.s53.pooled(subset))
        for a in ev.s53.ARMS:
            g=[r for r in dynamics if r['arm']==a+sig]
            assert len(g)==3
            combined.append(dict(arm=a+sig,**{k:sum(r[k] for r in g) for k in keys}))
    save('summary.csv',pooled);save('mechanism.csv',combined)
if __name__=='__main__':assess()
