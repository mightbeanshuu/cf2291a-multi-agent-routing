import sys, numpy as np
from functools import cmp_to_key
t=open(sys.argv[1]).read().split(); n=int(t[0]); L0=float(t[1]); B=float(t[2])
A=np.array(t[3:3+4*n],float).reshape(n,4); o=A[:,1]; pin=A[:,2]
p=[int(x)-1 for x in open(sys.argv[2]).read().split()]
sm=sorted(range(n),key=cmp_to_key(lambda a,b:-1 if o[a]*pin[b]<o[b]*pin[a] else (1 if o[a]*pin[b]>o[b]*pin[a] else 0)))
rk=[0]*n
for i,a in enumerate(sm): rk[a]=i
def cost(order):
    c=0;T=0
    for a in order: c+=pin[a]*T; T+=o[a]
    return c
Cs=cost(sm); Cf=cost(p); print("n",n,"regret/B",(Cf-Cs)/B)
pr=[rk[a] for a in p]
res=[]
for cut in range(10,n,max(1,n//12)):
    fr=[];curf=None
    for k in range(n):
        if pr[k]<=cut:
            if curf is None: curf=[]
            curf.append(p[k])
        else:
            if curf: fr.append(curf)
            curf=None
    if curf: fr.append(curf)
    comps=[(sum(o[a] for a in f),sum(pin[a] for a in f),cost(f)) for f in fr]+[(o[sm[r]],pin[sm[r]],0.0) for r in range(cut+1,n)]
    comps.sort(key=cmp_to_key(lambda x,y:-1 if x[0]*y[1]<y[0]*x[1] else 1))
    c=0;T=0
    for O,P,ic in comps: c+=ic+P*T; T+=O
    res.append((cut,len(fr),round((c-Cs)/B,4)))
print("cut F LBregret/B"); print(res)
