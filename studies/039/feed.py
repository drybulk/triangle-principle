from core import *
def send():
    for w,i,k,s,ticks in tracks():
        names=sorted(set(a for o in s for e in o for a in e),key=lambda a:(midi(a),a))
        print(w,i,k,len(names),len(s))
        ix={a:j for j,a in enumerate(names)}
        rngs=[Random(39000+i*10+j) for j in range(4)]
        for t,o in zip(ticks,s):
            ms=masks(o,rngs)
            opts=options(o) if ms[1] else {}
            print(t,len(o),*(ix[a] for e in sorted(o) for a in e),len(opts))
            if opts:
                for m in ms:assert m in opts
                for m in ms:print(len(m),*(ix[a] for p in sorted(m) for a in p))
                for m,v in opts.items():print(v,len(m),*(ix[a] for p in sorted(m) for a in p))
if __name__=='__main__':send()
