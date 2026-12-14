#!/usr/bin/env python3
"""m13: S ~ U[0,100], R = clip(S/100 + N(0,sigma)) (probe43: R .75 on S>=50, .25 on S<50; corr .92). args: src dst seed [sigma]"""
import random,sys
src,dst,seed=sys.argv[1],sys.argv[2],int(sys.argv[3]);sig=float(sys.argv[4]) if len(sys.argv)>4 else .123
lines=open(src).read().split('\n');n=int(lines[0].split()[0]);rng=random.Random(seed)
S=[[0.0]*n for _ in range(n)];R=[[0.0]*n for _ in range(n)]
for i in range(n):
    for j in range(n):
        if i!=j:
            s=rng.randrange(100001)/1000;S[i][j]=s;R[i][j]=min(1,max(0,round(s/100+rng.gauss(0,sig),3)))
for i in range(n):
    lines[1+n+i]=' '.join(f'{x:.3f}' for x in S[i]);lines[1+2*n+i]=' '.join(f'{x:.3f}' for x in R[i])
open(dst,'w').write('\n'.join(lines))
