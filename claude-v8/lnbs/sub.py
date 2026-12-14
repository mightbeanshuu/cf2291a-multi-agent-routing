#!/usr/bin/env python3
"""sub.py IN ORDER a b OUTSUB MAPFILE : window [a,b] (0-based positions) of ORDER as a standalone instance.
Anchors: ord[a-1] fixed at position 1 and ord[b+1] fixed at the last position (window [1,1] / [len,len]).
Q of the subinstance is set so Q'+G' equals the global Q+G (same linearisation); L' = L + sum o before the anchor."""
import sys
IN,ORD,a,b,OUT,MAP=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]),sys.argv[5],sys.argv[6]
tok=open(IN).read().split();p=0
def nx():
    global p;p+=1;return tok[p-1]
n=int(nx());L=int(nx());B=int(nx())
A=[[nx() for _ in range(4)] for _ in range(n)]
S=[[float(nx()) for _ in range(n)] for _ in range(n)];R=[[float(nx()) for _ in range(n)] for _ in range(n)]
m=int(nx());E=[(int(nx())-1,int(nx())-1) for _ in range(m)];W=[(int(nx()),int(nx())) for _ in range(n)]
od=[int(x)-1 for x in open(ORD).read().split()]
lo=max(0,a-1);hi=min(n-1,b+1);ids=od[lo:hi+1];k=len(ids);ix={v:i for i,v in enumerate(ids)}
Lp=L+sum(int(A[od[j]][1]) for j in range(lo))
Q=sum(float(x[0]) for x in A);G=sum(S[od[j]][od[j+1]] for j in range(n-1))
Gw=sum(S[od[j]][od[j+1]] for j in range(lo,hi))
qx=(Q+G-Gw)/k
o=[];o.append('%d %d %d'%(k,Lp,B))
for v in ids:o.append('%.6f %s %s %s'%(qx,A[v][1],A[v][2],A[v][3]))
for v in ids:o.append(' '.join('%g'%S[v][u] for u in ids))
for v in ids:o.append(' '.join('%g'%R[v][u] for u in ids))
ee=[(ix[x],ix[y]) for x,y in E if x in ix and y in ix]
o.append(str(len(ee)))
for x,y in ee:o.append('%d %d'%(x+1,y+1))
for i,v in enumerate(ids):
    if lo<a and i==0:o.append('1 1')
    elif hi>b and i==k-1:o.append('%d %d'%(k,k))
    else:
        l,r=W[v];o.append('%d %d'%(max(1,l-lo),min(k,r-lo)))
open(OUT,'w').write('\n'.join(o)+'\n');open(MAP,'w').write(' '.join(str(v) for v in ids)+' %d %d'%(lo,hi))
