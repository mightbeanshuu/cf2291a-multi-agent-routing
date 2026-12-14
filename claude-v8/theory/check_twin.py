import random
random.seed(5)
for t in range(2000):
    n=random.randint(3,12);L0=random.randint(0,30)
    o=[random.randint(0,50) for _ in range(n)];p=[random.randint(1,30) for _ in range(n)]
    order=list(range(n));random.shuffle(order)
    def cost(q):
        T=L0;c=0
        for x in q:c+=p[x]*T;T+=o[x]
        return c
    a,b=sorted(random.sample(range(n),2));x,y=order[a],order[b];M=order[a+1:b]
    OM=sum(o[z] for z in M);PM=sum(p[z] for z in M)
    q=order[:];q[a],q[b]=y,x
    pred=OM*(p[x]-p[y])-PM*(o[x]-o[y])+(o[y]*p[x]-o[x]*p[y])
    assert cost(q)-cost(order)==pred
print("twin-exchange formula verified on 2000 random swaps")
