"""Independent direct prefix execution on the chorales and a local counterfactual."""
from core import *
import pandas as pd
from math import factorial
def trace(i,t,q,s):
    rows=[]
    for arm in ['live','mute','omitNext']:
        x=y=q
        for j in range(t-1,t+64):
            o=s[j] if j<len(s) and (arm=='live' or j==t-1 or (arm=='omitNext' and j!=t+1)) else empty
            x,a,b,c=step(x,o)
            y,g,f,w=step(y,o,raw(o) if j==t-1 else empty)
            assert g<=a and f<=b and w<=c
            rows.append(dict(song=i,arm=arm,t=j+1,input=str(sorted(o)),G=len(a),F=len(b),W=len(c),dG=len(a-g),dF=len(b-f),dW=len(c-w),dP=len(x[1]-y[1]),diff=str(sorted(c-w)) if len(c-w)<=4 else ''))
    save('case8',rows)
def main():
    data=pd.read_csv('runs.csv')
    ref=pd.read_csv(D.parent/'034/raw.csv')
    ref=ref[(ref['mode']==1)&(ref.m==0)&(ref.arm=='cold')&(ref.rep==0)]
    z=data[(data.world=='bach')&(data.k==8)&(data.arm==0)].set_index('id')
    for key in ['G','F']:
        r=ref[ref['read']==key].set_index('song')
        for a,b in [('n','cand'+key),('h','hit'+key),('births','birth')]:assert (r[a]==z[b]).all()
    out=[]
    for w,i,k,s,ticks in tracks():
        if w!='bach':continue
        q=start(k);cnt=Counter()
        for j,o in enumerate(s):
            if i==8 and k==8 and j==287:trace(i,j+1,q,s)
            paths=raw(o)
            if len(o)<=1 or paths:
                # Explicit prefix writes. Cache the order-independent reads.
                h,p=q
                seen=p.union(*h)
                q0,g,f,allW=step(q,o)
                fixed={x for x in allW if x[:2] in p}
                small=set()
                for order in permutations(sorted(o)):
                    prefix=seen
                    extra=set()
                    for a,b in order:
                        if (a,b) not in p:extra.update((a,b,c) for x,c in prefix if x==b and c!=a)
                        prefix=prefix|{(a,b)}
                    miss=allW-fixed-extra
                    assert extra<=allW and miss=={(a,b,c) for a,b,c in hide(order,paths) if (a,b) not in p and (b,c) not in seen}
                    small.add(frozenset(miss))
                    if len(o)<=1:assert not miss
                cnt['single']+=len(o)==1;cnt['blank']+=not o
                if paths:
                    cnt['orders']+=factorial(len(o));cnt['sensitive']+=len(small)>1
                    assert empty in small
                    cnt['open']+=len(set().union(*small))
                    cnt['Poverlap']+=sum((a,b) in p for a,b,c in paths)
                    cnt['stored']+=sum((a,b) not in p and (b,c) in seen for a,b,c in paths)
                q=q0
            else:q=step(q,o)[0]
        out.append(dict(id=i,k=k,**{key:cnt[key] for key in 'single blank orders sensitive open Poverlap stored'.split()}))
    save('verification',out)
if __name__=='__main__':main()
