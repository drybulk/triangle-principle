"""A finite diagnostic, not a training set. Strings ab and abc denote edges and witnesses."""
import csv
from collections import Counter,deque
from itertools import permutations,product

def step(h,obs,xor,omit):
    g=set.union(*h);f=h[-1]
    W={a+b+c for a,b in g for x,c in g if b==x and a!=c and
       (((a+b in f) != (b+c in f)) if xor else (a+b in f))}
    p={t[0]+t[2] for t in W-{omit}}
    h.append(p|obs)
    return g,W,p,set.union(*h)

def run(X,k,xor,block=None):
    h=deque([set() for _ in range(k)],maxlen=k)
    return {t:step(h,o,xor,block if t==4 else None) for t,o in enumerate(X,1)}
def save(file,items):
    with open(file,'w') as f:
        w=csv.DictWriter(f,fieldnames=list(items[0]),lineterminator='\n')
        w.writeheader();w.writerows(items)
def fmt(s):return ' '.join(sorted(s))
def experiment():
    rows=[];pred=[]
    for case,swap,k,xor in product(['pivot','diamond'],[0,1],[1,2,3],[0,1]):
        if case=='pivot':
            start=['ab','db'];last={'bc','ce'};outs=['ae','de'];nodes='abcde'
        else:
            start=['ax','ab'];last={'xc','bc','ce'};outs=['ae'];nodes='abxce'
        if swap:start.reverse()
        a,b=start[1]
        w=a+b+'c';z=a+'ce'
        X=[{start[0]},{start[1]},last,set(),set()]
        A=run(X,k,xor);B=run(X,k,xor,w)
        first=(w in A[4][1] and a+'c' not in A[4][0] and a+'c' in A[4][3]-B[4][3])
        second=(first and z in A[5][1]-B[5][1] and a+'e' not in A[5][0] and a+'e' in A[5][3]-B[5][3])
        assert second==bool(xor and (k==2 or (case=='pivot' and k==3)))
        for t in [4,5]:
            g,v,p,u=A[t]
            rows.append(dict(case=case,swap=swap,k=k,rule='XOR' if xor else 'G3',
                             t=t,omit=w,before=fmt(g),W=fmt(v),P=fmt(p),G=fmt(u),
                             cutW=fmt(B[t][1]),cutP=fmt(B[t][2]),cutG=fmt(B[t][3]),
                             stage1=int(first),stage2=int(second)))
        if case!='pivot' or k!=2 or not xor:continue
        # A common noninteracting write at t=5 ensures both arms have candidates at t=6.
        Y=X[:4]+[{'eb'}]
        full=run(Y,k,xor)[5][3];cut=run(Y,k,xor,w)[5][3]
        assert full=={a+'c',a+'e','eb'} and cut=={'eb'}
        freq=Counter(x for o in Y for x in o)
        online={x for x in freq if freq[x]==max(freq.values())}
        for x,y in permutations(nodes,2):
            target=x+y
            pred.append(dict(swap=swap,target=target,full=int(target in full)/len(full),
                             cut=int(target in cut)/len(cut),online=int(target in online)/len(online)))
    save('mini.csv',rows);save('mini_score.csv',pred)
    times=[]
    for swap,at in product([0,1],range(3,7)):
        a='a' if swap else 'd'
        X=[{'db'},{'ab'}] if swap else [{'ab'},{'db'}]
        X+=[{'bc'},set(),set(),set(),set()]
        X[at-1].add('ce')
        w=a+'bc';z=a+'ce'
        A=run(X,2,1);B=run(X,2,1,w)
        used=[t for t in [5,6,7] if z in A[t][1]-B[t][1] and a+'e' in A[t][3]-B[t][3]]
        assert used=={3:[5],4:[],5:[6],6:[]}[at]
        times.append(dict(swap=swap,ce_tick=at,second=used[0] if used else 0,
                         W5=fmt(A[5][1]),W6=fmt(A[6][1]),W7=fmt(A[7][1])))
    save('mini_time.csv',times)
    print(len(rows),len(times),len(pred))
if __name__=='__main__':experiment()
