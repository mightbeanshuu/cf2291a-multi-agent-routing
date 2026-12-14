#!/usr/bin/env python3
"""mirror4: re-dress an existing instance (keeps q, pin, pout, S, R; keeps o unless spread>0) with the cost/window structure
measured by stat7/stat8 (11 Dec): planted order = Smith rank + N(0, noise*n), windows [pos-x,pos+y], x,y~U[0,hw*n] on a share wf,
B = slack*C_smith (raised only if the planted order with windows cannot fit), random numbering, precedence pairs along the planted order.
usage: gen_m4.py SRC.in OUT.in seed m_per_n slack wf [hw=0.1] [spread=0] [noise=0.10]"""
import sys, numpy as np
src,out,seed,mn=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4]);slack=float(sys.argv[5]);wf=float(sys.argv[6])
hw=float(sys.argv[7]) if len(sys.argv)>7 else .1;spread=float(sys.argv[8]) if len(sys.argv)>8 else 0.;noise=float(sys.argv[9]) if len(sys.argv)>9 else .10
t=open(src).read().split();n=int(t[0]);L=int(t[1])
ag=np.array(t[3:3+4*n],float).reshape(n,4);rest=t[3+4*n:];S=np.array(rest[:n*n]).reshape(n,n);R=np.array(rest[n*n:2*n*n]).reshape(n,n)
rng=np.random.default_rng(seed)
o=ag[:,1].astype(np.int64);pin=ag[:,2].astype(np.int64);pout=ag[:,3].astype(np.int64)
def pc(order,o):
    oo=o[order];T=L+np.concatenate(([0],np.cumsum(oo)[:-1]));return float((pin[order]*T).sum()+(pout[order]*oo).sum())
o2=o
if spread>0:
    key=np.log((o+1)/pin);mu=key.mean()
    def make(k): return np.clip(np.round(pin*np.exp(mu+k*(key-mu))),0,50000).astype(np.int64)
    lo,hi=0.0,1.0
    for _ in range(40):
        k=(lo+hi)/2;oo=make(k);sm=np.argsort(oo/pin,kind='stable');cs=pc(sm,oo);cr=pc(sm[::-1],oo)
        if (cr-cs)/(slack*cs)>spread: hi=k
        else: lo=k
    o2=make(lo)
sm=np.argsort(o2/pin,kind='stable');cs=pc(sm,o2);rk=np.empty(n,int);rk[sm]=np.arange(n)
planted=np.argsort(rk+rng.normal(0,noise*n,n),kind='stable');pos=np.empty(n,int);pos[planted]=np.arange(n)
cp=pc(planted,o2);B=int(slack*cs)
l=np.zeros(n,int);r=np.full(n,n-1)
w=rng.random(n)<wf;H=max(1,int(hw*n))
x=rng.integers(0,H+1,n);y=rng.integers(0,H+1,n)
l[w]=np.maximum(0,pos[w]-x[w]);r[w]=np.minimum(n-1,pos[w]+y[w])
edges=set();m=mn*n;span=max(2,int(0.2*n))
while len(edges)<m:
    i=int(rng.integers(0,n-1));j=min(n-1,i+1+int(rng.integers(0,span)))
    if i<j: edges.add((planted[i],planted[j]))
perm=rng.permutation(n);inv=np.empty(n,int);inv[perm]=np.arange(n)
with open(out,'w') as f:
    f.write(f"{n} {L} {B}\n")
    for k in range(n):
        a=perm[k];f.write(f"{t[3+4*a]} {o2[a]} {pin[a]} {pout[a]}\n")
    for M in (S,R):
        for k in range(n): f.write(' '.join(M[perm[k]][perm])+'\n')
    f.write(f"{len(edges)}\n")
    for (u,v) in sorted(edges): f.write(f"{inv[u]+1} {inv[v]+1}\n")
    for k in range(n): f.write(f"{l[perm[k]]+1} {r[perm[k]]+1}\n")
open(out+".planted","w").write(" ".join(str(inv[x]+1) for x in planted)+"\n")
print(out,'n',n,'B/Cs %.4f'%(B/cs),'planted/Cs %.4f'%(cp/cs),'m',len(edges),'rho %.3f'%(np.corrcoef((l+r)[w]/2,rk[w])[0,1] if w.sum()>2 else 0))
