from run import SONGS,play
from collections import defaultdict
def search():
    best=[]
    for s in SONGS:
        seq={t:o for t,_,o in play(s)}
        g={};past=set();f=set()
        for t,o in seq.items():
            out=defaultdict(set)
            for a,b in g:out[a].add(b)
            paths=defaultdict(list)
            for a,b in f:
                for c in out[b]-{a}:paths[a,c].append(b)
            h=paths.keys()|o
            for a,c in seq.get(t+1,set())-past-o-g.keys():
                if len(paths.get((a,c),[]))!=1:continue
                if s["id"]==29 and t==27:
                    assert (a,c)==("A","D") and paths[a,c]==["G"]
                    assert ("A","G") in seq[26] and not o and len(h)==13 and len(h&seq[28])==2
                b,=paths[a,c]
                assert (a,b) in f and (b,c) in g
                best.append((len(h),s['id'],t,a,b,c,sorted(seq[t+1]),(c,a) in past))
            g={e:v-1 for e,v in g.items() if v>1}|dict.fromkeys(h,8)
            past.update(o);f=h
    print(len(best),sorted(best)[:5])
if __name__=='__main__':search()
