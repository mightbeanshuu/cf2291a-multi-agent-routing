#!/usr/bin/env python3
"""Exact multi-parent prefix-set crossover: state (k, parent p) = built prefix has set(p[:k]) and ends with p[k-1].
Switch p->p' at k allowed when set(p[:k]) == set(p'[:k]). Cost is additive under equal prefix sets; links linearised
with W = S/(Q+G*) - .002R (G* = best parent G), then exact score of the child. usage: gx.py INST PARENT..."""
import sys,math,numpy as np
inst=sys.argv[1];P=[[int(x)-1 for x in open(f).read().split()] for f in sys.argv[2:]]
t=open(inst).read().split();n=int(t[0]);L=int(t[1]);B=int(t[2]);off=3+4*n
q=[float(t[3+4*i]) for i in range(n)];o=[int(t[4+4*i]) for i in range(n)];pin=[int(t[5+4*i]) for i in range(n)];po=[int(t[6+4*i]) for i in range(n)]
Sm=np.array(t[off:off+n*n],float).reshape(n,n);Rm=np.array(t[off+n*n:off+2*n*n],float).reshape(n,n)
Q=sum(q);U=Q+100*(n-1)
def ev(s):
    T=L;C=0
    for x in s:C+=pin[x]*T+po[x]*o[x];T+=o[x]
    G=sum(Sm[a,b] for a,b in zip(s,s[1:]));E=sum(Rm[a,b] for a,b in zip(s,s[1:]))
    return 100*(Q+G)/U*math.exp(-C/B)*math.exp(-.002*E),C,G
sc=[ev(p) for p in P];Gs=max(x[2] for x in sc)
for i,(v,C,G) in enumerate(sc):print('parent',i,round(v,4),'C/B %.4f'%(C/B))
W=Sm/(Q+Gs)-.002*Rm
# prefix-set hashes
import random;rnd=[random.getrandbits(62) for _ in range(n)]
H=[[0]*(n+1) for _ in P]
for i,p in enumerate(P):
    for k in range(n):H[i][k+1]=H[i][k]^rnd[p[k]]
cost=lambda x,T:(pin[x]*T+po[x]*o[x])/B
m=len(P);NEG=-1e18
val=[NEG]*m;back=[[None]*m for _ in range(n+1)]
for i in range(m):val[i]=-cost(P[i][0],L)
Tk=[[L]*(n+1) for _ in P]
for i,p in enumerate(P):
    for k in range(n):Tk[i][k+1]=Tk[i][k]+o[p[k]]
cuts=0
for k in range(1,n):
    nv=[NEG]*m
    groups={}
    for i in range(m):groups.setdefault(H[i][k],[]).append(i)
    if any(len(g)>1 for g in groups.values()):cuts+=1
    for g in groups.values():
        for j in g:
            x=P[j][k];best=NEG;arg=None
            for i in g:
                if val[i]==NEG:continue
                v=val[i]+W[P[i][k-1],x]
                if v>best:best,arg=v,i
            nv[j]=best-cost(x,Tk[j][k]);back[k][j]=arg
    val=nv
j=max(range(m),key=lambda i:val[i]);child=[None]*n
for k in range(n-1,-1,-1):
    child[k]=P[j][k]
    if k>0:j=back[k][j]
assert sorted(child)==list(range(n))
v,C,G=ev(child);print('budget ok' if C<=B else 'OVER BUDGET','cut positions',cuts,'child',round(v,4),'C/B %.4f'%(C/B),'best parent',round(max(x[0] for x in sc),4),'gain %+.4f%%'%(100*(v/max(x[0] for x in sc)-1)))
open(inst.split('/')[-1]+'.child','w').write(' '.join(str(x+1) for x in child)+'\n')
