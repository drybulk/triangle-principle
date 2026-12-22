from verify import *

def case(x,mode,t1,c1,birth,t2,c2):
    _,_,start,s,_=next(r for r in trials() if r[:2]==(27,x))
    s[start]|={(M,x),(x,M)}
    g={};branches={}
    for t in range(1,t2+2):
        old=g
        g,w=tick(old,s[t],mode)
        if t in [t1,t2]:branches[t]=cut(old,c1 if t==t1 else c2)
        if t==birth:
            branches[t]=old
            assert tick(old,set(),mode)[0].get((M,c2))==8
        if t==22 and mode==0:
            branches['omit']=old
        if t==16 and mode==0:
            assert (M,'d','B-') in w
            branches['relay']=old
        for k,h in branches.items():
            skip=(M,c2) if k==birth==t else (M,'B-') if k=='relay' and t==16 else None
            obs=set() if k=='omit' and t==22 else s[t]
            r,v=tick(h,obs,mode,skip)
            branches[k]=r
            if t in (t1+1,t2+1,birth+1):
                a,b=[{e for e in z if M not in e} for z in [w,v]]
                print(mode,k,t,len(a),len(b),a==b,g==r,outgoing(r))
                if t==t2+1 and mode==1:
                    if k==t1:assert a==b
                    else:assert a-b=={('a','A','B-')} and not b-a
                if t==t2+1 and mode==0:assert ('a','A','A-') in a-b
case('d',0,14,'d',23,33,'A')
case('e-',1,17,'c',24,25,'A')

# Full state recurrence and actual triangle sets after the score.
_,_,start,s,_=next(r for r in trials() if r[:2]==(27,'d'))
s[start]|={(M,'d'),('d',M)}
g={};states=[];ws=[]
for t in range(1,161):
    old=g
    g,w=tick(g,s.get(t,set()),0)
    if t>=157:
        states.append(g);ws.append({e for e in w if M not in e})
        print(t,counts(g),len(ws[-1]),len(g.keys()-old.keys()))
assert states[0]==states[2] and states[1]==states[3] and ws[1]!=ws[2]
