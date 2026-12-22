from pairs import *
sys.path.insert(0,str(Path(__file__).resolve().parent.parent/'033'))
# Independent set replay. The 33rd study imports its own run.py.
del sys.modules['run']
from verify import tick
s=SONGS[12];seq={t:o for t,_,o in play(s)}
g={};a=b=None;last=set()
for t in range(1,119):
    h,w=tick(g,seq[t],0)
    if t==106:
        assert ('dd','ff') not in seq[t] and h['dd','ff']==8
        print('write',sorted(e for e in w if e[0]=='dd' and e[2]=='ff'))
        cut,_=tick(g,seq[t],0,('dd','ff'))
        assert h.keys()==cut.keys()
        print('age after cut',cut['dd','ff'])
    if t==107:
        ac,wc=tick(cut,seq[t],0);a=(h,w);print('G after cut equal',ac.keys()==h.keys())
    if t==117:b=(h,w)
    if t in (107,117):
        print(t,sorted(last),sorted(seq[t+1]),len(h),len(w))
    if seq[t]:last=seq[t]
    g=h
assert a[0].keys()==b[0].keys()
def margin(x):
    def value(w):
        y={(a,c) for a,b,c in w}
        return len(y&seq[108])-len(y&seq[118])
    return value(x)-value(b[1])
assert ('dd','ff','ee') in a[1]-wc and margin(a[1])==1 and margin(wc)==0
print('difference',len(a[1]^wc))
