#!/usr/bin/env python3
"""sparse family model B (official #10/#23): S = sparse random matrix (density d, values U(0,100]), zero elsewhere; q~0;
R ~ U[0,.92] everywhere; 18% windowed around a planted order (Smith rank + noise); B = slack*Cs.
usage: gen_sparse_r.py OUT n seed [d=0.0178] [slack=1.6] [sigma=0.10] [vlo=87] [rmax=0.96]
Calibrated to official probes 23-25: ~8 strong links per row, S ~ U[vlo,100], risk independent."""
import sys, numpy as np
out=sys.argv[1];n=int(sys.argv[2]);seed=int(sys.argv[3])
g=lambda i,d: float(sys.argv[i]) if len(sys.argv)>i else d
d,slack,sigma,vlo,rmax=g(4,.0178),g(5,1.6),g(6,.10),g(7,87),g(8,.96)
rng=np.random.default_rng(seed)
q=np.round(rng.random(n),3);o=rng.integers(0,50001,n);pin=rng.integers(1,10001,n);pout=rng.integers(1,10001,n);L=int(rng.integers(1,200001))
def cost(order):
    oo=o[order];T=L+np.concatenate(([0],np.cumsum(oo)[:-1]));return float((pin[order]*T).sum()+(pout[order]*oo).sum())
sm=np.argsort(o/pin,kind='stable');rk=np.empty(n,int);rk[sm]=np.arange(n);cs=cost(sm)
c=np.argsort(rk+rng.normal(0,sigma*n,n),kind='stable');pos=np.empty(n,int);pos[c]=np.arange(n)
cp=cost(c);B=int(max(slack*cs,cp*1.001))
S=np.where(rng.random((n,n))<d,np.round(rng.uniform(vlo,100,(n,n)),3),0.0);R=np.round(rng.random((n,n))*rmax,3)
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
rv=cost(sm[::-1]);print(out,'n',n,'spread/B %.2f'%((rv-cs)/B),'meanS %.2f rowmax %.1f'%(S.sum()/(n*(n-1)),S.max(axis=1).mean()),'B/Cs %.3f'%(B/cs))
