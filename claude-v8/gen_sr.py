#!/usr/bin/env python3
"""Replace S and R of an instance by the independent model measured on the judge (stat13, probes 23/24):
S: 61% below 50 (skewed low, mean ~17), 29% uniform on [50,90), 10% uniform on [90,100]; R ~ U[0,rmax] independent.
usage: gen_sr.py IN OUT seed [rmax=0.96] [p90=0.10] [p50=0.39] [lowmax=0: old low mixture; >0: low part U[0,lowmax]]"""
import sys,numpy as np
src,out,seed=sys.argv[1],sys.argv[2],int(sys.argv[3]);rmax=float(sys.argv[4]) if len(sys.argv)>4 else .96
p90=float(sys.argv[5]) if len(sys.argv)>5 else .10;p50=float(sys.argv[6]) if len(sys.argv)>6 else .39;lowmax=float(sys.argv[7]) if len(sys.argv)>7 else 0.
t=open(src).read().split();n=int(t[0]);head=t[:3+4*n];rest=t[3+4*n+2*n*n:]
rng=np.random.default_rng(seed);u=rng.random((n,n));v=rng.random((n,n))
S=np.where(u<p90,90+10*v,np.where(u<p50,50+40*v,(lowmax*rng.random((n,n)) if lowmax>0 else np.where(v<.45,6*rng.random((n,n)),50*rng.random((n,n))))))
R=rng.random((n,n))*rmax;np.fill_diagonal(S,0);np.fill_diagonal(R,0)
with open(out,'w') as f:
    f.write(' '.join(head[:3])+'\n')
    for i in range(n):f.write(' '.join(head[3+4*i:7+4*i])+'\n')
    for M in (S,R):
        for i in range(n):f.write(' '.join('%.3f'%x for x in M[i])+'\n')
    m=int(rest[0]);f.write(str(m)+'\n')
    for i in range(m):f.write(rest[1+2*i]+' '+rest[2+2*i]+'\n')
    w=rest[1+2*m:]
    for i in range(n):f.write(w[2*i]+' '+w[2*i+1]+'\n')
print(out,'meanS %.1f P50 %.3f P90 %.3f meanR %.3f'%(S.mean(),(S>=50).mean(),(S>=90).mean(),R.mean()))
