import random
from fractions import Fraction as F
random.seed(3)
for trial in range(300):
    n=random.randint(2,9);L0=random.randint(0,50)
    o=[random.randint(0,60) for _ in range(n)];p=[random.randint(1,40) for _ in range(n)]
    def cost(order):
        t=L0;c=0
        for x in order: c+=p[x]*t; t+=o[x]
        return c
    sm=sorted(range(n),key=lambda x:(F(o[x],p[x]),x))
    rank={x:i for i,x in enumerate(sm)}
    order=list(range(n));random.shuffle(order)
    pos={x:i for i,x in enumerate(order)}
    inv=sum(abs(o[i]*p[j]-o[j]*p[i]) for i in range(n) for j in range(n) if rank[i]<rank[j] and pos[i]>pos[j])
    assert cost(order)-cost(sm)==inv,(trial)
    # threshold form: integral over rho of X(rho), X = sum_{h high before l low} p_h p_l
    keys=sorted(set(F(o[x],p[x]) for x in range(n)))
    integ=0
    for a,b in zip(keys,keys[1:]):
        mid=(a+b)/2
        X=sum(p[h]*p[l] for h in range(n) for l in range(n) if F(o[h],p[h])>mid and F(o[l],p[l])<mid and pos[h]<pos[l])
        integ+=X*(b-a)
    assert integ==inv
print("identity verified on 300 random instances (exact rational arithmetic)")
