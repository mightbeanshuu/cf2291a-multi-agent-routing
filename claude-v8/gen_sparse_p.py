#!/usr/bin/env python3
"""sparse family model C (official #10/#23, probes stat22/stat35, 11 Dec): strong links = union of K random permutations, each link kept
with probability keep (in- and out-degree nearly regular: mean K*keep, CV ~.15), strong S ~ N(86,1), all other S = 0; R ~ U[0,1] iid;
q ~ U[0,1]; 21% windowed around planted = Smith rank + N(0,.02n); B = slack*C_smith.
usage: gen_sparse_p.py OUT n seed [slack=1.6] [K=10] [keep=0.8] [smean=86] [ssd=1]"""
import sys, numpy as np
out=sys.argv[1];n=int(sys.argv[2]);seed=int(sys.argv[3])
g=lambda i,d: float(sys.argv[i]) if len(sys.argv)>i else d
slack,K,keep,smean,ssd=g(4,1.6),int(g(5,10)),g(6,.8),g(7,86),g(8,1.)
rng=np.random.default_rng(seed)
q=np.round(rng.random(n),3);o=rng.integers(0,50001,n);pin=rng.integers(1,10001,n);pout=rng.integers(1,10001,n);L=int(rng.integers(1,200001))
def cost(order):
    oo=o[order];T=L+np.concatenate(([0],np.cumsum(oo)[:-1]));return float((pin[order]*T).sum()+(pout[order]*oo).sum())
sm=np.argsort(o/pin,kind='stable');rk=np.empty(n,int);rk[sm]=np.arange(n);cs=cost(sm)
c=np.argsort(rk+rng.normal(0,.02*n,n),kind='stable');pos=np.empty(n,int);pos[c]=np.arange(n)
B=int(max(slack*cs,cost(c)*1.001))
S=np.zeros((n,n))
for k in range(K):
    while True:
        p=rng.permutation(n)
        if not (p==np.arange(n)).any(): break
    for a in range(n):
        if rng.random()<keep: S[a,p[a]]=np.clip(rng.normal(smean,ssd),smean-3*ssd,smean+3*ssd)
R=np.round(rng.random((n,n)),3);np.fill_diagonal(R,0);S=np.round(S,3)
l=np.zeros(n,int);r=np.full(n,n-1);w=rng.random(n)<.21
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
deg=(S>0).sum(1);ind=(S>0).sum(0);print(out,'out %.2f cv %.3f in cv %.3f'%(deg.mean(),deg.std()/deg.mean(),ind.std()/ind.mean()))
