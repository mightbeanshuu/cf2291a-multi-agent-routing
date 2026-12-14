#!/usr/bin/env python3
"""suf.py IN PREFIXFILE GFULL OUTSUB MAP : suffix completion instance. Anchor = last prefix agent at sub position 1."""
import sys
IN,PF,GF,OUT,MAP=sys.argv[1],sys.argv[2],float(sys.argv[3]),sys.argv[4],sys.argv[5]
tok=open(IN).read().split();p=0
def nx():
    global p;p+=1;return tok[p-1]
n=int(nx());L=int(nx());B=int(nx())
A=[[nx() for _ in range(4)] for _ in range(n)]
S=[[nx() for _ in range(n)] for _ in range(n)];R=[[nx() for _ in range(n)] for _ in range(n)]
m=int(nx());E=[(int(nx())-1,int(nx())-1) for _ in range(m)];W=[(int(nx()),int(nx())) for _ in range(n)]
pre=[int(x) for x in open(PF).read().split()];k=len(pre);ps=set(pre)
ids=[pre[-1]]+[v for v in range(n) if v not in ps];kk=len(ids);ix={v:i for i,v in enumerate(ids)}
Lp=L+sum(int(A[v][1]) for v in pre[:-1])
Q=sum(float(x[0]) for x in A);qx=(Q+GF*(k-1)/(n-1))/kk
o=['%d %d %d'%(kk,Lp,B)]
for v in ids:o.append('%.6f %s %s %s'%(qx,A[v][1],A[v][2],A[v][3]))
for v in ids:o.append(' '.join(S[v][u] for u in ids))
for v in ids:o.append(' '.join(R[v][u] for u in ids))
ee=[(ix[x],ix[y]) for x,y in E if x in ix and y in ix]
o.append(str(len(ee)))
for x,y in ee:o.append('%d %d'%(x+1,y+1))
for i,v in enumerate(ids):
    if i==0:o.append('1 1')
    else:
        l,r=W[v];o.append('%d %d'%(max(2,l-(k-1)),min(kk,r-(k-1))))
open(OUT,'w').write('\n'.join(o)+'\n');open(MAP,'w').write(' '.join(str(v) for v in ids))
