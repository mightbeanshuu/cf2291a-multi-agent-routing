#!/usr/bin/env python3
# base_ord.py OUT n seed : ordinary agent rows (q U[0,100], o U[0,50000], pin/pout U[1,10000], L U[1,200000]); S=0, R~U[0,1]; no edges, full windows
import sys,numpy as np
out,n,seed=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]);rng=np.random.default_rng(seed)
q=rng.integers(0,100001,n)/1000;o=rng.integers(0,50001,n);pi=rng.integers(1,10001,n);po=rng.integers(1,10001,n);L=int(rng.integers(1,200001))
R=rng.random((n,n));np.fill_diagonal(R,0)
sm=np.argsort(o/pi,kind='stable');T=L+np.concatenate(([0],np.cumsum(o[sm])[:-1]));cs=int((pi[sm]*T).sum()+(po*o).sum())
with open(out,'w') as f:
    f.write('%d %d %d\n'%(n,L,cs*3))
    for i in range(n):f.write('%.3f %d %d %d\n'%(q[i],o[i],pi[i],po[i]))
    for i in range(n):f.write(' '.join(['0']*n)+'\n')
    for i in range(n):f.write(' '.join('%.3f'%x for x in R[i])+'\n')
    f.write('0\n')
    for i in range(n):f.write('1 %d\n'%n)
