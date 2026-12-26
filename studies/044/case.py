"""Separate an old promotion from a late local write and its downstream hits."""
from verify import *
def history(song,at,e,cut=None):
    g={};f=set();L=set();out={}
    for t,j,i in play(SONGS[song-1]):
        adj=defaultdict(set)
        for x,y in g:adj[x].add(y)
        w={(x,b,y) for x,b in g for y in adj[b] if y!=x and (((x,b) in f)!=((b,y) in f))}
        if isinstance(cut,tuple) and cut[0]==t:w.remove(cut[1])
        p={(x,y) for x,b,y in w}
        out[t]=(set(g),w,i,i&set(g))
        if isinstance(cut,int) and t==cut:p.discard(e)
        for a in p|i:
            if a in i:
                long=g.get(a,(0,''))[1] in ('D','L') and not (cut=='promotion' and t==at and a==e)
                g[a]=(t+32,'L') if long else (t+8,'O')
            elif a not in g:g[a]=(t+4,'D')
        g={a:v for a,v in g.items() if v[0]>t}
        f=(i|p)&g.keys()
        if t>=at+32:break
    return out

if __name__=='__main__':
    for song,tt,at,e,t,tri,j,hit in [
            (4,68,72,('C#','D#'),95,('ee','C#','D#'),104,('B','e')),
            (18,123,124,('f#','e'),146,('d','f#','e'),148,('d','e'))]:
        h,z,y,u=[history(song,at,e,cut) for cut in (None,'promotion',(t,tri),tt)]
        assert e not in h[tt][0] and e not in h[tt][2] and e in h[at][2]
        assert not any(e in h[q][2] for q in range(at+1,j))
        assert hit in h[j][3]-z[j][3]-y[j][3]
        assert (hit in u[j][3])==(song==4)
        print(song,sorted(v for v in h[tt][1] if v[::2]==e))
        print('after birth ablation, return before confirmation', [m for m in range(tt+1,at) if e not in u[m][0] and e in u[m+1][0]])
        for arm in (h,z,y,u):
            print(t,e in arm[t][0],tri[::2] in arm[t+1][0],j,sorted(arm[j][3]),len(arm[j][0]))
        print('preconditions',[(v,v in h[t][0],v in h[t-1][2]) for v in (tri[:2],tri[1:])])
    for arm in ['fixed','short4','world4','repeat4','all4']:
        g={};f=set()
        for t,j,o in play(SONGS[17]):
            if t==148:
                print(arm,('d','e') in g,('f#','e') in g)
                break
            adj=defaultdict(set)
            for x,y in g:adj[x].add(y)
            p={(x,z) for x,y in g for z in adj[y] if x!=z and (((x,y) in f)!=((y,z) in f))}
            for e in p|o:
                q=g.get(e,(0,'-'))[1]
                if arm=='fixed':g[e]=t+8,'O'
                elif e in o:
                    live=arm=='all4' or q=='L' or (arm=='world4' and q=='D') or (arm=='repeat4' and q=='O')
                    g[e]=(t+32,'L') if live else (t+8,'O')
                elif e not in g:g[e]=t+4,'D'
            g={e:v for e,v in g.items() if v[0]>t}
            f=(p|o)&g.keys()
