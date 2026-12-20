"""Recompute and embed the actual post-score orbits from Bach chorale 38."""
import json, sys
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from score import SONGS, play

def frames():
    song = next(s for s in SONGS if s['id']==38)
    def advance(g,f,obs=()):
        outgoing={i:[] for i,j in g}
        for i,j in g:
            outgoing[i].append(j)
        w=sorted((i,j,k) for i,j in f for k in outgoing.get(j,()) if i!=k)
        used={(i,j) for i,j,k in w}|{(j,k) for i,j,k in w}
        fire=({(i,k) for i,j,k in w}|set(obs))-used
        h={e:t-1 for e,t in g.items() if t>1}
        h.update(dict.fromkeys(fire,life))
        return h,fire,w
    output={}
    for life in (6,8):
        g,f={},set()
        for end,_,obs in play(song,4):
            g,f,_=advance(g,f,obs)
        output['end']=end
        states=[]
        seen={}
        while (key:=(frozenset(g.items()),frozenset(f))) not in seen:
            seen[key]=len(states)
            h,l,w=advance(g,f)
            states.append({'g':[[a,b,g[a,b]] for a,b in sorted(g)],'f':sorted(f),'w':w})
            g,f=h,l
        onset=seen[key]
        states=states[onset:]
        assert len(states)==2*(life+1)
        ws=[s['w'] for s in states]
        assert all(ws!=ws[d:]+ws[:d] for d in range(1,len(ws)))
        output[str(life)]={'onset':onset,'states':states}
    return output

if __name__=='__main__':
    p=HERE/'listen-025.html'
    html=p.read_text(encoding='utf8')
    tag='<script id="frames" type="application/json">'
    start=html.index(tag)+len(tag)
    end=html.index('</script>',start)
    p.write_text(html[:start]+json.dumps(frames(),separators=(',',':'))+html[end:],encoding='utf8')
