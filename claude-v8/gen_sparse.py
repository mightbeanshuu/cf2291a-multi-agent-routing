#!/usr/bin/env python3
"""sparse family model (official #10/#23): q~0, S ~0 except one planted Hamiltonian path (S in [80,100]) whose order is
Smith rank + noise; R on path edges U[0,rp], elsewhere U[0,.92]; 18% windowed around planted positions; B = slack*Cs.
usage: gen_sparse.py OUT n seed [sigma=0.10] [slack=1.6] [rp=0.5] [bg=1.0] [extra=0]   (extra = extra strong successors per row)"""
import sys, numpy as np
out=sys.argv[1];n=int(sys.argv[2]);seed=int(sys.argv[3])
g=lambda i,d: float(sys.argv[i]) if len(sys.argv)>i else d
sigma,slack,rp,bg,extra=g(4,.10),g(5,1.6),g(6,.5),g(7,1.0),int(g(8,0))
rng=np.random.default_rng(seed)
q=np.round(rng.random(n),3);o=rng.integers(0,50001,n);pin=rng.integers(1,10001,n);pout=rng.integers(1,10001,n);L=int(rng.integers(1,200001))
def cost(order):
    oo=o[order];T=L+np.concatenate(([0],np.cumsum(oo)[:-1]));return float((pin[order]*T).sum()+(pout[order]*oo).sum())
sm=np.argsort(o/pin,kind='stable');rk=np.empty(n,int);rk[sm]=np.arange(n);cs=cost(sm)
c=np.argsort(rk+rng.normal(0,sigma*n,n),kind='stable');pos=np.empty(n,int);pos[c]=np.arange(n)
cp=cost(c);B=int(max(slack*cs,cp*1.001))
S=np.round(rng.random((n,n))*bg,3);R=np.round(rng.random((n,n))*.92,3)
for k in range(n-1):
    S[c[k],c[k+1]]=round(rng.uniform(80,100),3);R[c[k],c[k+1]]=round(rng.uniform(0,rp),3)
for _ in range(extra):
    for u in range(n):
        v=int(rng.integers(0,n))
        if v!=u and S[u,v]<50: S[u,v]=round(rng.uniform(80,100),3);R[u,v]=round(rng.uniform(0,rp),3)
dd,dlo,drm=g(9,0.0),g(10,0.0),g(11,.92)
if dd>0:
    mask=(rng.random((n,n))<dd)&(S<50)
    S=np.where(mask,np.round(rng.uniform(dlo,100,(n,n)),3),S);R=np.where(mask,np.round(rng.random((n,n))*drm,3),R)
np.fill_diagonal(S,0);np.fill_diagonal(R,0)
l=np.zeros(n,int);r=np.full(n,n-1);w=rng.random(n)<.18
x=rng.integers(0,int(.1*n)+1,n);y=rng.integers(0,int(.1*n)+1,n);l[w]=np.maximum(0,pos[w]-x[w]);r[w]=np.minimum(n-1,pos[w]+y[w])
perm=rng.permutation(n)
with open(out,'w') as f:
    f.write(f"{n} {L} {B}\n")
    for k in range(n):
        a=perm[k];f.write(f"{q[a]:.3f} {o[a]} {pin[a]} {pout[a]}\n")
    for M in (S,R):
        MM=M[perm][:,perm]
        for k in range(n): f.write(' '.join(f"{v:.3f}" for v in MM[k])+'\n')
    f.write("0\n")
    for k in range(n): f.write(f"{l[perm[k]]+1} {r[perm[k]]+1}\n")
inv=np.empty(n,int);inv[perm]=np.arange(n)
open(out.replace('.in','.witness'),'w').write(' '.join(str(inv[a]+1) for a in c)+'\n')
print(out,'n',n,'B/Cs %.3f'%(B/cs),'planted C/B %.4f'%(cp/B),'smith C/B %.4f'%(cs/B))
