#!/usr/bin/env python3
"""faith/gen_rw.py: re-centre the windows of an existing copy on a noisier reference order.
Keeps n, L, agents, S, R and edges of SRC (adds Smith-agreeing edges like gen_wt.py if SRC has none and mn>0).
ref = topological order (edges) by key Smith rank + N(0, noise*n); every windowed agent's window is shifted by
(ref pos - Smith rank), widths kept, clipped, widened to contain ref pos. B = max(slack*C_smith or SRC B, cost(ref)*1.001).
usage: gen_rw.py SRC OUT seed noise [slack(0=keep SRC B)] [mn EG ECL]"""
import sys, heapq, numpy as np
a=sys.argv; src,out,seed,noise=a[1],a[2],int(a[3]),float(a[4])
slack=float(a[5]) if len(a)>5 else 0.0
mn,EG,ECL=[float(x) for x in (a[6:9]+['0','.1','.12'][len(a[6:9]):])]
t=open(src).read().split(); n=int(t[0]); L=int(t[1]); B0=int(t[2]); p=3
ag=t[p:p+4*n]; p+=4*n
o=np.array(ag[1::4],float).astype(np.int64); pin=np.array(ag[2::4],float).astype(np.int64); pout=np.array(ag[3::4],float).astype(np.int64)
S=t[p:p+n*n]; p+=n*n; R=t[p:p+n*n]; p+=n*n
m=int(t[p]); p+=1
edges=set((int(t[p+2*k])-1,int(t[p+2*k+1])-1) for k in range(m)); p+=2*m
lw=np.array(t[p:p+2*n:2],int)-1; rw=np.array(t[p+1:p+2*n:2],int)-1
rng=np.random.default_rng(seed)
def pc(order):
    oo=o[order]; T=L+np.concatenate(([0],np.cumsum(oo)[:-1])); return float((pin[order]*T).sum()+(pout[order]*oo).sum())
sm=np.argsort(o/pin,kind='stable'); cs=pc(sm); rk=np.empty(n,int); rk[sm]=np.arange(n)
if not edges and mn>0:
    M=int(mn*n); G=max(2,int(EG*n)); CL=max(1,int(ECL*n)); i=int(rng.integers(0,max(1,n-6*CL)))
    for _ in range(min(CL,M)):
        j=i+int(rng.integers(1,7))
        if j>=n: break
        edges.add((int(sm[i]),int(sm[j]))); i=j
    g=0
    while len(edges)<M and g<100000:
        g+=1; i=int(rng.integers(0,n-1)); j=i+int(rng.integers(1,G+1))
        if j<n: edges.add((int(sm[i]),int(sm[j])))
key=rk+rng.normal(0,noise*n,n)
outs=[[] for _ in range(n)]; indeg=[0]*n
for u,v in edges: outs[u].append(v); indeg[v]+=1
h=[(key[i],i) for i in range(n) if indeg[i]==0]; heapq.heapify(h); ref=[]
while h:
    _,u=heapq.heappop(h); ref.append(u)
    for v in outs[u]:
        indeg[v]-=1
        if indeg[v]==0: heapq.heappush(h,(key[v],v))
assert len(ref)==n, 'cyclic edges'
ref=np.array(ref); pos=np.empty(n,int); pos[ref]=np.arange(n); cr=pc(ref)
win=(lw>0)|(rw<n-1); d=pos-rk
l=lw.copy(); r=rw.copy()
l[win]=np.clip(lw[win]+d[win],0,n-1); r[win]=np.clip(rw[win]+d[win],0,n-1)
l=np.minimum(l,pos); r=np.maximum(r,pos)
l[~win]=0; r[~win]=n-1
B=int(max(slack*cs if slack>0 else B0, cr*1.001))
with open(out,'w') as f:
    f.write(f"{n} {L} {B}\n")
    for k in range(n): f.write(' '.join(ag[4*k:4*k+4])+'\n')
    for M_ in (S,R):
        for k in range(n): f.write(' '.join(M_[k*n:(k+1)*n])+'\n')
    f.write(f"{len(edges)}\n")
    for (u,v) in sorted(edges): f.write(f"{u+1} {v+1}\n")
    for k in range(n): f.write(f"{l[k]+1} {r[k]+1}\n")
print(out,'n',n,'B/Cs %.4f'%(B/cs),'B0/Cs %.4f'%(B0/cs),'ref/Cs %.4f'%(cr/cs),'m',len(edges),'win',int(win.sum()))
