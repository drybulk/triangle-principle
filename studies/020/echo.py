from witness import edges,sub
from run import *
def trace(song,i,X,Y,rate=4):
    d=SONGS[song-1]
    v=sorted(set(itertools.chain.from_iterable(d['seq']))-{'rest'})
    ids={p:j for j,p in enumerate(v)}
    x,y=ids[X],ids[Y]
    state=((0,)*len(v),)*2
    for j,t,obs in play(d,rate):
        prev=state
        inc=encode(obs,ids)
        state=advance(state,inc)
        if j==i:
            fresh=state[0][x]&~(prev[0][x]|inc[x])
            print('piece',song,'tick',j,'fresh',sorted(v[k] for k in bits(fresh)))
            restriction=x,y,state[0][x]&~fresh
            alt=state
        if j>i:
            alt=advance(alt,inc,restriction if j==i+1 else None)
            missing=edges(sub(state[1],alt[1]),v)
            if j<=i+5:
                F,G=edges(prev[1],v),edges(prev[0],v)
                print(j,sorted(obs),[(a,sorted(w for r,w in F if a==r and (w,c) in G),c) for a,c in sorted(missing)],'stored',sorted(edges(sub(state[0],alt[0]),v)))
            if alt==state:
                print('equal',j)
                break
if __name__=='__main__':
    for event in [(53,21,'a','cc'),(20,13,'e','c#'),(16,17,'G','e'),(9,18,'G','F#'),(43,28,'f#','e')]:
        trace(*event)
