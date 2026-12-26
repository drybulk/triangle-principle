"""Independent sparse replay of clean trials and causal online comparators."""
from collections import Counter
import pandas as pd
df=pd.read_csv('delay.csv')
def world(action,d,flip=False,visible=True):
    # common start, action 0/1, cue, outcome
    path={-3:{'bx','by'},-2:{'ab'},d-2:{'qa'}}
    if visible:path[0]={'a'+'xy'[action]}
    path[d]={'q'+'xy'[action^flip]}
    return path

def replay(path,d,mode):
    G={};F=set()
    for t in range(-3,d):
        I=path.get(t,set())
        P={a+c for a,b in G for j,c in G if b==j and a!=c and
           ((a+b in F)!=(b+c in F))}
        Y={}
        for e in G.keys()|P|I:
            s,h=G.get(e,('',0))
            if e in I:
                long=(mode=='all' or s=='L' or (mode=='world' and s=='D')
                      or (mode=='repeat' and s=='O'))
                Y[e]=('L',32) if long else ('O',8)
            elif e not in G or (mode=='fixed' and e in P):
                Y[e]=(s or 'D',8 if mode=='fixed' else 4)
            elif h>1:Y[e]=(s,h-1)
        G=Y
        F=(I|P)&G.keys()
    return set(G)&{'qx','qy'}

def pick(n,truth):
    best=max(n['qx'],n['qy'])
    tied={e for e in ('qx','qy') if n[e]==best}
    return len(tied&truth)/len(tied)

out=[]
for d in sorted(df.delta.unique()):
    for mode in ('world','short','repeat','fixed','all'):
        for visible in (True,False):
            for flip in (False,True):
                edges=Counter()
                context=[Counter(),Counter()]
                for lap in range(2):
                    g=online=conditional=covered=false=0
                    updates=[]
                    for u in (0,1):
                        stream=world(u,d,flip,visible)
                        pred=replay(stream,d,mode)
                        truth=stream[d]
                        past=edges.copy()
                        for t,I in stream.items():
                            if t<d:past.update(I)
                        online+=pick(past,truth)
                        conditional+=pick(context[u],truth)
                        g+=pick(Counter(pred),truth)
                        covered+=len(pred&truth);false+=len(pred-truth)
                        updates.append((u,stream))
                    # Each branch sees identical previous batches. Outcome only now enters history.
                    for u,stream in updates:
                        context[u].update(stream[d])
                        for I in stream.values():edges.update(I)
                    if visible and not flip:
                        r=df.query("start=='paths' and noise=='quiet' and arm==@mode and delta==@d").iloc[0]
                        assert covered==r.hit and false==r.falseHit
                    if not visible:assert g==1
                    assert online==1 and conditional==1+lap
                    out.append((d,mode,visible,flip,lap,g/2,online/2,conditional/2))
pd.DataFrame(out,columns='delta arm visible flip priorPairs graph online conditional'.split()).to_csv('online.csv',index=False)
assert (df.hit==df.only+df.both).all() and (df.falseHit==df.wrong+df.both).all()
assert (df.n==df.only+df.wrong+df['empty']+df.both).all()
assert (df['read']==df.hit).where(df.arm!='cutRead',True).all()
for key,z in df.groupby(['start','noise','delta']):
    w=z.set_index('arm')
    assert w.at['world','falseHit']-w.at['cutReg','falseHit']==w.at['world','fpRemoved']-w.at['world','fpAdded']
    assert w.at['world','hit']-w.at['cutReg','hit']==w.at['world','tpRemoved']-w.at['world','tpAdded']
    if key[1]=='apart':
        quiet=df.query("start=='paths' and noise=='quiet' and delta==@key[2]").set_index('arm')
        for k in ['hit','falseHit','pair','empty']:assert (w[k]==512*quiet[k]).all()
df['forced']=.5+.5*(df.hit-df.falseHit)/df.n
df['abstainZero']=(df['only']+.5*df.both)/df.n
df['reverse']=1-df.forced
df['wide']=df.wideOne/df.n
df['pairRate']=2*df.pair/df.n
df[['start','noise','delta','arm','forced','abstainZero','reverse','wide','pairRate']].round(8).to_csv('score.csv',index=False)
z=pd.read_csv('tail.csv')
assert len(z)==512 and z.seed.nunique()==512
print(z.groupby('period').size(),.5+(z.margin/z.period).mean()/4)
# Reconstruct per-action masks for exact equal-size comparison from the paired replay.
raw=pd.read_csv('pairs.csv')
for (noise,d),z in raw.groupby(['noise','delta']):
    z=z[z.other=='short']
    r=df.query("noise==@noise and delta==@d and start=='paths' and arm=='world'").iloc[0]
    assert z.hit.sum()==r.hit and z.falseHit.sum()==r.falseHit
out=[]
for (noise,d,arm),z in raw.groupby(['noise','delta','other']):
    w=z.hit+z.falseHit
    v=z.h+z.f
    m=w.clip(upper=v)
    a=m*z.hit/w.clip(lower=1)
    b=m*z.h/v.clip(lower=1)
    rates=((z.hit-z.falseHit)-(z.h-z.f)).groupby(z.seed).sum()/4
    out.append([noise,d,arm,len(z),m.sum(),a.sum(),b.sum(),rates.mean(),rates.sem()])
pd.DataFrame(out,columns='noise delta other n budget world control forcedDiff pairedSE'.split()).round(8).to_csv('matched.csv',index=False)
