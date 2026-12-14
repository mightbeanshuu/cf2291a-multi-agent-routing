import sys, numpy as np
from functools import cmp_to_key
t=open(sys.argv[1]).read().split(); n=int(t[0]); L0=float(t[1]); B=float(t[2])
A=np.array(t[3:3+4*n],float).reshape(n,4); o=A[:,1]; pin=A[:,2]
Sm=np.array(t[3+4*n:3+4*n+n*n],float).reshape(n,n); R=np.array(t[3+4*n+n*n:3+4*n+2*n*n],float).reshape(n,n)
sm=sorted(range(n),key=cmp_to_key(lambda a,b:-1 if o[a]*pin[b]<o[b]*pin[a] else (1 if o[a]*pin[b]>o[b]*pin[a] else 0)))
rk=[0]*n
for i,a in enumerate(sm): rk[a]=i
def cost(order):
    c=0;T=0
    for a in order: c+=pin[a]*T; T+=o[a]
    return c
for f in sys.argv[2:]:
    p=[int(x)-1 for x in open(f).read().split()]
    G=sum(Sm[p[k],p[k+1]] for k in range(n-1)); E=sum(R[p[k],p[k+1]] for k in range(n-1))
    d=np.mean([abs(rk[p[k]]-k) for k in range(n)]); st=np.mean([abs(rk[p[k+1]]-rk[p[k]]) for k in range(n-1)])
    print(f.split('/')[-1],"S/link %.2f R/link %.3f regret/B %.4f disp %.1f step %.1f"%(G/(n-1),E/(n-1),(cost(p)-cost(sm))/B,d,st))
