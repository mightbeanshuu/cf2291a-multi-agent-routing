#!/usr/bin/env python3
"""Planted-path copy of a windowed-tight test (#9/#22 model from probes PC-PI): keep agents, windows, edges of SRC;
hidden path = REF order (window-feasible); path links S~U[ps0,100], R~U[0,rmaxp]; other pairs S from LOW model, R~U[0,1].
usage: gen_plant.py SRC REF OUT seed [ps0=80] [rmaxp=.18] [lowtop=80] [ps1=100] [lowbot=0]"""
import sys,numpy as np
src,ref,out,seed=sys.argv[1:5];seed=int(seed)
ps0=float(sys.argv[5]) if len(sys.argv)>5 else 80.;rmaxp=float(sys.argv[6]) if len(sys.argv)>6 else .18;lowtop=float(sys.argv[7]) if len(sys.argv)>7 else 80.;ps1=float(sys.argv[8]) if len(sys.argv)>8 else 100.;lowbot=float(sys.argv[9]) if len(sys.argv)>9 else 0.
t=open(src).read().split();n=int(t[0]);head=t[:3+4*n];rest=t[3+4*n+2*n*n:]
order=[int(x)-1 for x in open(ref).read().split()][:n]
rng=np.random.default_rng(seed)
S=lowbot+rng.random((n,n))*(lowtop-lowbot);R=rng.random((n,n))
for k in range(n-1):
    a,b=order[k],order[k+1];S[a,b]=ps0+(ps1-ps0)*rng.random();R[a,b]=rmaxp*rng.random()
np.fill_diagonal(S,0);np.fill_diagonal(R,0)
with open(out,'w') as f:
    f.write(' '.join(head[:3])+'\n')
    for i in range(n):f.write(' '.join(head[3+4*i:7+4*i])+'\n')
    for M in (S,R):
        for i in range(n):f.write(' '.join('%.3f'%x for x in M[i])+'\n')
    f.write(' '.join(rest)+'\n')
