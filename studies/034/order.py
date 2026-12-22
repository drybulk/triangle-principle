from report import *
d=aggregate()
rows=[]
for m in ('00','10','11','20','21','30','31'):
    for real,other in [('cold','coldMix'),('same','sameMix'),('same','tail'),('same','other')]:
        for k in ('h','births','F1','n'):
            def value(a,i):
                x=d[m,a,'G',i]
                return x[k] if k in x else stats(x)[k]
            diff=[value(real,i)-value(other,i) for i in range(1,61)]
            rows.append(dict(model=m,real=real,vs=other,metric=k,mean=mean(diff),higher=sum(v>1e-9 for v in diff),lower=sum(v< -1e-9 for v in diff)))
write('order',rows)
