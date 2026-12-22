from core import *
def experiment():
    w,i,k,s,ts=next(v for v in tracks() if v[0:3]==('bach',34,4))
    path=('D','d','g');con=('D','g')
    assert raw(s[85])=={path}
    records=[];cycles=[]
    for arm in ['atomic','cut','frozen','restore','mute','muteCut']:
        q=start(k);seen={};series=[]
        for j,orig in enumerate(s+[empty]*64,1):
            o=empty if j>86 and arm.startswith('mute') else orig
            mask=raw(o) if arm in ['frozen','restore'] else empty
            q,g,f,W=step(q,o,mask)
            if j==86:
                assert con not in g
                if arm in ['cut','muteCut']:
                    assert path in W
                    W.remove(path)
                elif arm=='restore':
                    assert path not in W
                    W.add(path)
                q=(q[0],frozenset((a,c) for a,b,c in W))
                assert (con in q[1])==(arm in ('atomic','restore','mute'))
            if j>=86 and (j>=204 or arm.startswith('mute')):
                if q in seen and not series:
                    l=seen[q];cycle=[r for r in records if r['arm']==arm and r['t']>=l]
                    series=[(l,j-l,[(r['G'],r['F'],r['W']) for r in cycle])]
                    a=q;ws=[]
                    for _ in cycle:
                        a,_,_,ww=step(a,empty)
                        ws.append(ww)
                    period=next(h for h in range(1,len(ws)+1) if all(ws[b]==ws[(b+h)%len(ws)] for b in range(len(ws))))
                    cycles.append(dict(arm=arm,stateStart=l,period=j-l,wPeriod=period,Gafter=len(g),Fafter=len(f)))
                    if arm=='mute':
                        assert period==2
                        def exchange(z):
                            return {tuple({'d':'g','g':'d'}.get(v,v) for v in p) for p in z}
                        assert ws[0]!=ws[1] and exchange(ws[0])==ws[1]
                        assert all(exchange(x)==y for x,y in zip(q[0]+(q[1],),step(q,empty)[0][0]+(step(q,empty)[0][1],)))
                seen[q]=j
            if j>=86:
                fixed=int(step(q,empty)[0]==q) if j>=204 else 0
                records.append(dict(arm=arm,t=j,G=len(g),F=len(f),W=len(W),P=len(q[1]),Dout=len([1 for a,c in q[1] if a=='D']),checkFixed=fixed if j>=204 else ''))
        assert series
        cycles[-1].update(Gafter=len(g),Fafter=len(f))
    save('cut',records);save('cycles',cycles)
if __name__=='__main__':experiment()
