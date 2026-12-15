#!/usr/bin/env python3
"""faith/gen_cl.py: clustered copy with EQUAL cluster sizes (hidden #6/#19: symmetric corr ~.62, row-mean spread ~.8-1.05).
Keeps agents, R, edges, windows of SRC. S: k equal clusters; within pairs S = lo + (100-lo)*Beta-ish mix of a symmetric
draw (weight rho) and an own draw; between pairs S ~ U[0,bmax].  usage: gen_cl.py SRC OUT seed k lo rho bmax"""
import sys,numpy as np
a=sys.argv;src,out,seed,k=a[1],a[2],int(a[3]),int(a[4]);lo,rho,bmax=map(float,a[5:8]);g=float(a[8]) if len(a)>8 else 1.0
t=open(src).read().split();n=int(t[0]);p=3+4*n
rng=np.random.default_rng(seed)
lab=rng.permutation(np.arange(n)%k)
same=lab[:,None]==lab[None,:]
Z=rng.random((n,n));Z=np.triu(Z,1);Z=Z+Z.T
W=rng.random((n,n))
within=lo+(100-lo)*(rho*Z+(1-rho)*W)**g
between=rng.random((n,n))*bmax
S=np.where(same,within,between);np.fill_diagonal(S,0)
t[p:p+n*n]=['%.3f'%x for x in S.ravel()]
# write back keeping the original line layout: header, agents, S rows, rest
lines=open(src).read().split('\n')
outl=lines[:1+n]+[' '.join('%.3f'%x for x in S[i]) for i in range(n)]+lines[1+2*n:]
open(out,'w').write('\n'.join(outl))
