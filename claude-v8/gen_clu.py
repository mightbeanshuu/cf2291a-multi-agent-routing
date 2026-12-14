#!/usr/bin/env python3
"""Clustered family model (#6/#19): K random clusters (cliques); intra-cluster S strong (2/9 in [90,100], 7/9 in [50,90)), inter-cluster S ~ U[0,lowmax]; R ~ U[0,1] iid.
usage: gen_clu.py IN OUT seed [K=11] [lowmax=30]"""
import sys,numpy as np
src,out,seed=sys.argv[1],sys.argv[2],int(sys.argv[3]);K=int(sys.argv[4]) if len(sys.argv)>4 else 11;lowmax=float(sys.argv[5]) if len(sys.argv)>5 else 30.
t=open(src).read().split();n=int(t[0]);head=t[:3+4*n];rest=t[3+4*n+2*n*n:]
rng=np.random.default_rng(seed);c=rng.integers(0,K,n);same=c[:,None]==c[None,:];u=rng.random((n,n));v=rng.random((n,n))
S=np.where(same,np.where(u<2/9,90+10*v,50+40*v),lowmax*v);R=rng.random((n,n));np.fill_diagonal(S,0);np.fill_diagonal(R,0)
with open(out,'w') as f:
    f.write(' '.join(head[:3])+'\n')
    for i in range(n):f.write(' '.join(head[3+4*i:7+4*i])+'\n')
    for M in (S,R):
        for i in range(n):f.write(' '.join('%.3f'%x for x in M[i])+'\n')
    m=int(rest[0]);f.write(str(m)+'\n')
    for i in range(m):f.write(rest[1+2*i]+' '+rest[2+2*i]+'\n')
    w=rest[1+2*m:]
    for i in range(n):f.write(w[2*i]+' '+w[2*i+1]+'\n')
print(out,'meanS %.1f P50 %.3f P90 %.3f'%(S.mean(),(S>=50).mean(),(S>=90).mean()))
