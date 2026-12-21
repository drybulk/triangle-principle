from roles import *
def scan(s):
    seq={t:o for t,_,o in play(s)}
    t0=next(t for t in seq if seq[t])
    notes=set(sum(s['seq'],[]))-{'rest'}
    rows=[];events=[]
    for x in sorted(set.union(*(set(e) for e in seq[t0])))+[None]:
        seed={(x,M),(M,x)} if x else set()
        g={};count=late=peak=idle=last=0;old=[];swap=0
        for t in range(t0,len(seq)+65):
            o=seq.get(t,set())
            if t==t0:o=o|seed
            out=defaultdict(set);act=defaultdict(set)
            for (a,b),v in g.items():
                out[a].add(b)
                if v==8:act[a].add(b)
            h=set(o)
            for a,bs in act.items():
                z=set()
                for b in bs:
                    if not out[b]-{a}:idle+=1
                    z.update(out[b])
                z.discard(a)
                h.update((a,c) for c in z)
                if M in bs and t>t0+8 and a!=x:
                    unique=out[M]-{a,x}
                    for b in bs-{M}:unique-=out[b]
                    for c in sorted(unique):
                        if (a,c) in o:continue
                        old.append((t,a,c))
            r={e:v-1 for e,v in g.items() if v>1}
            r.update(dict.fromkeys(h,8))
            for j,a,c in reversed(old):
                if j!=t:break
                nxt=sorted(b for u,b in r if u==c and b not in (M,a))
                if not nxt:continue
                cut=g.copy();del cut[M,c]
                assert step(g,o)[0]==r
                b=step(cut,o)[0]
                assert (a,c,nxt[0]) in step(r)[1]-step(b)[1]
                past=next((v for v in events if v[1]!=c and (M,v[1]) not in g and v[2]==x and v[0]<t),None)
                swap+=int(bool(past))
                events.append([t,c,x,a,nxt[0],int((a,c) not in g),int(not seed&g.keys()),past[0] if past else 0,s['id']])
            if out[M]:last=t
            count+=len(h-g.keys()-o)
            if t>len(seq)+48:late+=len(h-g.keys()-o)
            peak=max(peak,len([1 for e in r if M not in e]))
            g=r
        rows.append([s['id'],x,t0,len(seq),last,peak,len(notes)*(len(notes)-1),idle,count,late,len(g),sum(v==8 for v in g.values()),swap])
    return rows,events
if __name__=='__main__':
    with Pool(5) as pool,open('fixed.csv','w') as f,open('replace.csv','w') as h:
        c=csv.writer(f,lineterminator='\n');r=csv.writer(h,lineterminator='\n')
        c.writerow('song anchor start end lastOutgoing peakOriginal possible unused new tailNew finalG finalF replaced'.split())
        r.writerow('t z anchor x next fresh noSeed previous song'.split())
        for rows,events in pool.imap(scan,SONGS):
            c.writerows(rows);r.writerows(events);f.flush();h.flush()
