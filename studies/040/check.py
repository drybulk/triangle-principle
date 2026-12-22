"""Check lineage compression against explicit families of voice strings."""
from itertools import combinations,product
def label(paths):
    n=0
    for p in paths:
        n|=(1<<p[0] if len(set(p))==1 else 16)|(1<<(5+p[0]))|(1<<(9+p[-1]))
    return n
paths=list(product(range(4),repeat=2))
families=list(combinations(paths,2))+[(p,) for p in paths]
for a,b in product(families,repeat=2):
    x,y=label(a),label(b)
    both=(x|y)&15
    mixed=(x|y)&16 or both&(both-1)
    z=(x&y&15)|(16 if mixed else 0)|(x&(15<<5))|(y&(15<<9))
    assert z==label([i+j for i,j in product(a,b)])
    eq={i[-1]==j[0] for i,j in product(a,b)}
    l=(x>>9)&15;r=(y>>5)&15
    assert bool(l&r)==(True in eq) and bool((l|r)&((l|r)-1))==(False in eq)
print(len(families)**2,'label checks')
