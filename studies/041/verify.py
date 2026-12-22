from tracks import *
def exact():
    X,opts=design('XOR','A')
    seqs=set();out=[]
    truth=list(play(s))
    for i,ps in enumerate(product(*opts)):
        ids=list(range(4));a=[X[0]]
        for row,p in zip(X[1:],ps):
            ids=[dict(p)[k] for k in ids]
            a.append([row[k] for k in ids])
        key=tuple(map(tuple,a))
        if key in seqs:continue
        seqs.add(key)
        same_input=sum(o!=r for (_,_,o),(_,_,r) in zip(truth,play(dict(s,seq=a))))
        ok,eight=test(a)
        out.append(dict(first=i,differentRows=same_input,target=ok,any8=eight))
    print(len(out),sum(v['target'] for v in out))
    save('exact',out)
    ends=[]
    for i in range(len(X)):
        cut=[['rest']*4]*i+s['seq'][i:]
        if same(cycle(dict(s,seq=cut),2)):ends.append(i+1)
    print('suffix',ends)
    save('suffix',[dict(first=i,match=int(i in ends)) for i in range(1,len(X)+1)])
def check():
    rows=list(csv.DictReader(open('summary.csv')))
    for rule,N,H in [('G3',80321,417),('XOR',1030690,4540)]:
        r,=[r for r in rows if r['rule']==rule and r['mode']=='truth' and r['clock']=='score']
        assert float(r['truth'])==10990 and float(r['candidates'])==N and float(r['hit'])==H
    for row in csv.DictReader(open('extra.csv')):
        if row['world']=='BWV848':
            r,=[r for r in rows if r['world']=='piano' and r['rule']=='XOR' and r['mode']==row['mode'] and r['how']=='hold']
            assert all(int(row[k])==float(r[l]) for k,l in [('totalN','onsetPred'),('totalH','onsetHit'),('writes','proposed')])
if __name__=='__main__':
    exact()
    check()
