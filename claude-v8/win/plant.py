#!/usr/bin/env python3
# plant.py INST(with S/R) PLANTED_ORDER TARGET_SCORE OUT [rp=.03]: set S on the planted order's n-1 links to one value s_p (R to rp)
# so that the planted order scores TARGET; prints s_p and planted score.
import sys,numpy as np
inst,pf,target,out=sys.argv[1],sys.argv[2],float(sys.argv[3]),sys.argv[4];rp=float(sys.argv[5]) if len(sys.argv)>5 else .03
t=open(inst).read().split();n=int(t[0]);L=int(t[1]);B=int(t[2])
ag=np.array(t[3:3+4*n],float).reshape(n,4);p=3+4*n
S=np.array(t[p:p+n*n],float).reshape(n,n);R=np.array(t[p+n*n:p+2*n*n],float).reshape(n,n);rest=t[p+2*n*n:]
pi=np.array(open(pf).read().split(),int)-1
q,o,pin,pout=ag[:,0],ag[:,1],ag[:,2],ag[:,3]
def score(S,R,pi):
    oo=o[pi];T=L+np.concatenate(([0],np.cumsum(oo)[:-1]));C=float((pin[pi]*T).sum()+(pout[pi]*oo).sum())
    G=S[pi[:-1],pi[1:]].sum();E=R[pi[:-1],pi[1:]].sum();U=q.sum()+100*(n-1)
    return 100*(q.sum()+G)/U*np.exp(-C/B)*np.exp(-.002*E),C/B
s0,cb=score(S,R,pi)
a,b=pi[:-1],pi[1:]
lo,hi=0.,100.
S2=S.copy();R2=R.copy();R2[a,b]=rp
for _ in range(50):
    mid=(lo+hi)/2;S2[a,b]=mid
    if score(S2,R2,pi)[0]<target: lo=mid
    else: hi=mid
S2[a,b]=hi;sc=score(S2,R2,pi)[0]
with open(out,'w') as f:
    f.write(' '.join(t[:3])+'\n')
    for i in range(n):f.write(' '.join(t[3+4*i:7+4*i])+'\n')
    for M in (S2,R2):
        for i in range(n):f.write(' '.join('%.3f'%x for x in M[i])+'\n')
    f.write(' '.join(rest)+'\n')
print('%s planted_raw %.3f C/B %.4f s_p %.2f rp %.2f planted %.4f target %.4f'%(out,s0,cb,hi,rp,sc,target))
