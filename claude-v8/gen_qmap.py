#!/usr/bin/env python3
"""Quantile-map the S matrix of an instance onto a piecewise-uniform target CDF (keeps pair ranking; ties broken randomly).
usage: gen_qmap.py in out "p1:a1-b1,p2:a2-b2,..." seed   (pieces in ascending S order, probs sum to 1)"""
import random,sys
src,dst,spec,seed=sys.argv[1],sys.argv[2],sys.argv[3],int(sys.argv[4])
pieces=[(float(p),float(ab.split('-')[0]),float(ab.split('-')[1])) for p,ab in (x.split(':') for x in spec.split(','))]
lines=open(src).read().split('\n');n=int(lines[0].split()[0]);rng=random.Random(seed)
S=[list(map(float,lines[1+n+i].split())) for i in range(n)]
cells=[(S[i][j],rng.random(),i,j) for i in range(n) for j in range(n) if i!=j];cells.sort()
N=len(cells);tot=sum(p for p,_,_ in pieces)
def target(q):
    acc=0
    for p,a,b in pieces:
        p/=tot
        if q<acc+p: return a+(b-a)*(q-acc)/p
        acc+=p
    return pieces[-1][2]
for k,(_,_,i,j) in enumerate(cells): S[i][j]=round(target((k+.5)/N),3)
for i in range(n): lines[1+n+i]=' '.join(f'{x:.3f}' for x in S[i])
open(dst,'w').write('\n'.join(lines))
