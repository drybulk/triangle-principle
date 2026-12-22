"""Study 33. Count exact reservation gaps, not gaps between consecutive firings."""
import sys,csv
from pathlib import Path
H=Path(__file__).resolve().parent
sys.path.insert(0,str(H.parent/'032'))
from piano32 import State,seq,D,K
M=0
start=min(t for t in seq if seq[t])
end=max(seq) if "--full" in sys.argv else start+2304
assert seq[start]=={(49,77)} and all(M not in e for s in seq.values() for e in s)
def run(x):
    a=State()
    contact={(M,x),(x,M)}
    silence=None
    wakes=[];mid=[];cuts=[]
    dueN=readN=births=tailbirth=0
    lostIn=lostOut=0
    for t in range(start,end+1):
        ext=seq.get(t,set())
        if t==start: ext=ext|contact
        prior=None
        if t<=1176 and t in a.q:prior=a.clone()
        if x==49 and t==1520:cut=a.clone({(M,77)})
        w,n,d,u=a.tick(t,ext)
        if x==49 and 1520<=t<=1540:
            cw,_,_,cu=cut.tick(t,ext)
            if t==1520:
                assert (77,68,73) in w&cw and (M,77,73) in w-cw and (77,73) in u-cu
                assert (77,73) in cut.q[t+D]-a.q[t+D]
            if t==1540:assert (49,77,73) in w^cw
        out=sum(b==M for b,c in a.g)
        active={e for s in a.q.values() for e in s if e[0]==M}
        if not lostIn and not any(c==M for b,c in a.g):lostIn=t
        if not lostOut and not out:lostOut=t
        if lostIn:assert not any(c==M for b,c in a.g)
        if lostOut:assert not out
        dueN+=sum(b==M for b,c in d)
        readN+=sum(b==M for b,c in d&u)
        births+=sum(b==M for b,c in n)
        if t>end-768:tailbirth+=sum(b==M for b,c in n)
        if silence is not None and active:
            assert all(any((M,b,c) in w and (b,c) in d for b in (x for x,y in d if y==c)) for _,c in active)
            wakes.append((silence,t,len(n&active)))
            if prior:
                for b,c in d:
                    if (M,b,c) not in w:continue
                    v=prior.clone()
                    v.q[t].remove((b,c))
                    for j in range(t,1177):
                        v.tick(j,seq.get(j,set()))
                        if any(a==M for s in v.q.values() for a,z in s):break
                    print('cancel',t,b,c,j,[e for e in v.g if e[0]==M])
            silence=None
        if out and not active and silence is None:silence=t
        if not out:silence=None
        for b,y,c in sorted(w):
            if y!=M:continue
            mid.append((t,b,c))
            if prior:
                v=prior.clone({(M,c)})
                v.tick(t,ext)
                print('remove',t,b,c,a.g.get((b,c)),v.g.get((b,c)),(b,c) in n)
                r=a.clone()
                for j in range(t+1,t+385):
                    W,N,_,_=r.tick(j,seq.get(j,set()))
                    V,P,_,_=v.tick(j,seq.get(j,set()))
                    delta=sorted(e for e in W^V if M not in e)
                    if delta:
                        cuts.append((t,j,delta[0]))
                        break
        if t==end-768:at_end=out,len(active)
    print(x,wakes,mid,cuts,flush=True)
    return [x,end,*wakes[0][:2],len(wakes),lostIn,lostOut,len(mid),len(cuts),*at_end,out,len(active),births,tailbirth,dueN,readN]
if __name__=='__main__':
    with open(H/('piano33-long.csv' if '--full' in sys.argv else 'piano33.csv'),'w') as f:
        writer=csv.writer(f,lineterminator='\n')
        writer.writerow('anchor end gapStart wake wakes noIn noOut actualMiddle cutW outPrior activePrior outEnd activeEnd births birthsLastSec due readDue'.split())
        for x in (49,77):
            row=run(x);writer.writerow(row);f.flush()
