from run import *
def period(xs):
    return next(i for i in range(1,len(xs)+1) if xs[i:]+xs[:i]==xs)
def check(i,seed):
    names,seq=bach(i)
    data=packet(names,seq,i,5,8,0,'local',seed,128)
    n=len(names)
    def edge(e):return names[e//n]+'>'+names[e%n]
    lines=subprocess.check_output(['/tmp/phase28'],input=data,text=True).splitlines()
    g=[];f=[];w=[]
    for l in lines[1:]:
        left,right=l.split(':')
        pairs=[tuple(map(int,x.split('/'))) for x in left.split()[1:]]
        g.append(set(e for e,b in pairs))
        f.append(set(e for e,b in pairs if b))
        w.append(set(map(int,right.split())))
    vary=set.union(*f)-set.intersection(*f)
    diff=set.union(*(a^b for a,b in zip(w,w[15:]))) if len(w)>15 else set()
    assert period(g)==1
    print(lines[0],period(g),period(f),period(w),len(diff),[edge(x) for x in sorted(vary)][:8],sorted(set(names[x//(n*n)] for x in diff)))
    if i==19 and seed==1:
        target=names.index("c")*n+names.index("A")
        print(subprocess.check_output(["/tmp/phase28",str(target)],input=data,text=True).strip(),len(g[0]))
        assert [j for j,row in enumerate(w) if any(x//n==target for x in row)]==[4,10,16,22,28]
        for j,row in enumerate(w):
            sources=sorted(names[x//n%n] for x in row if names[x//(n*n)]=="c" and names[x%n]=="A")
            if sources:print(j,sources)
        for e in sorted(vary)[:8]:
            print(edge(e),''.join(str(int(e in row)) for row in f),[j for j,row in enumerate(w) if any(x//n==e for x in row)])
        for x in sorted(diff)[:5]:
            print(edge(x//n),names[x%n],[j for j,row in enumerate(w) if x in row])
for d in csv.DictReader(open(HERE/'cycles.csv')):
    if d['clock']=='local' and int(d['changed_states']):check(int(d['song']),int(d['seed']))
