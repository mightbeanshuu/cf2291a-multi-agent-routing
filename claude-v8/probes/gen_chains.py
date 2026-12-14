#!/usr/bin/env python3
"""Chain-planted copy of #9/#22 (probes PC-PK): agents/windows/edges of SRC; base order = REF (aligned) or random perm
(mode rand) or REF with local shuffles (mode jit:K); order cut into NCH chains; chain links S~U[ps0,ps1], R~U[0,rmaxp];
other pairs S~U[lowbot,lowtop], R~U[0,1].
usage: gen_chains.py SRC REF OUT seed mode NCH [ps0=80 ps1=100 rmaxp=.18 lowbot=22 lowtop=78]"""
import sys,numpy as np
src,ref,out,seed,mode,nch=sys.argv[1:7];seed=int(seed);nch=int(nch)
ps0,ps1,rmaxp,lowbot,lowtop=[float(x) for x in (sys.argv[7:12]+['80','100','.18','22','78'][len(sys.argv[7:12]):])]
t=open(src).read().split();n=int(t[0]);head=t[:3+4*n];rest=t[3+4*n+2*n*n:]
rng=np.random.default_rng(seed)
order=[int(x)-1 for x in open(ref).read().split()][:n]
if mode=='rand':order=list(rng.permutation(n))
elif mode.startswith('jit'):
    K=float(mode[3:]);key=np.arange(n)+rng.normal(0,K,n);order=[order[i] for i in np.argsort(key)]
cuts=set(rng.choice(np.arange(1,n),nch-1,replace=False).tolist())
S=lowbot+rng.random((n,n))*(lowtop-lowbot);R=rng.random((n,n))
for k in range(n-1):
    if k+1 in cuts:continue
    a,b=order[k],order[k+1];S[a,b]=ps0+(ps1-ps0)*rng.random();R[a,b]=rmaxp*rng.random()
np.fill_diagonal(S,0);np.fill_diagonal(R,0)
with open(out,'w') as f:
    f.write(' '.join(head[:3])+'\n')
    for i in range(n):f.write(' '.join(head[3+4*i:7+4*i])+'\n')
    for M in (S,R):
        for i in range(n):f.write(' '.join('%.3f'%x for x in M[i])+'\n')
    f.write(' '.join(rest)+'\n')
