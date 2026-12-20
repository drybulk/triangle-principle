"""One-step intervention. The source of the omitted second premise stays active."""
from run import *


def changed(g, h, x):
    return g[x] & ~h[x]


def scan_returns(rate):
    with (HERE / f"returns-{rate}.csv").open("w", newline="") as out:
        w = csv.writer(out, lineterminator="\n")
        w.writerow("song tick row x y cut missing first_return stored_return rejoin".split())
        for song in SONGS:
            v = sorted(set(itertools.chain.from_iterable(song['seq'])) - {'rest'})
            ids = {a:i for i,a in enumerate(v)}
            state = ((0,)*len(v),)*2
            frames = []
            for j,t,obs in play(song,rate):
                prev = state
                edge = encode(obs,ids)
                state = advance(state,edge)
                new = tuple(n & ~(p|o) for n,p,o in zip(state[0],prev[0],edge))
                frames.append((state,edge,new,t))
            for i,(s,_,new,t) in enumerate(frames[:-1]):
                g,f = s
                if not any(new):
                    continue
                original,obs,_,_ = frames[i+1]
                for y,row in enumerate(f):
                    for x in bits(row):
                        if not new[x]:
                            continue
                        alt = advance(s,obs,(x,y,g[x] & ~new[x]))
                        if alt == original:
                            continue
                        missing = [v[c] for c in bits(changed(original[1],alt[1],y))]
                        first = stored = equal = 0
                        for j in range(i+2,len(frames)):
                            full,l,_,_ = frames[j]
                            alt = advance(alt,l)
                            if not first and changed(full[1],alt[1],x):
                                first = j+1
                            if not stored and changed(full[0],alt[0],x):
                                stored = j+1
                            if alt == full:
                                equal = j+1
                                break
                        w.writerow([song['id'],i+1,t,v[x],v[y],i+2,'|'.join(missing),first,stored,equal])
    rows = list(csv.DictReader((HERE / f"returns-{rate}.csv").open()))
    for k in ['cut','first_return','stored_return']:
        a = [r for r in rows if int(r[k])]
        print(rate,k,len(a),len({r['song'] for r in a}), 'not rejoined',sum(r['rejoin']=='0' for r in a))


if __name__ == '__main__':
    for rate in (4,8,0):
        scan_returns(rate)
