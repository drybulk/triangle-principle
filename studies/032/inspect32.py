from roles import *
def replay(song,t,x,y,lag,m):
    seq={t:o for t,_,o in play(SONGS[song-1])}
    a=b={}
    ports={(M,x),(x,M)} if m==M else set()
    for i in range(1,t+lag+1):
        o=seq[i]
        if i==t:
            assert (x,y) in o
            o=o|ports
        a=step(a,o)[0];b=step(b,o-{(x,y)} if i==t else o)[0]
    return a,b,seq
if __name__=='__main__':
    song,t,x,y,lag,m=sys.argv[1:];t=int(t);lag=int(lag)
    a,b,seq=replay(int(song),t,x,y,lag,m)
    print([(e,a.get(e),b.get(e)) for e in sorted(diff(a,b))])
    for j in range(t+lag+1,t+lag+17):
        o=seq.get(j,set())
        a,w,n=step(a,o);b,v,p=step(b,o)
        print(j,sorted(o),'mid',sorted(e for e in w^v if e[1]==m)[:4],'out',sorted(e for e in w^v if m not in e)[:3],'N',sorted(n-p)[:5],sorted(p-n)[:5])
