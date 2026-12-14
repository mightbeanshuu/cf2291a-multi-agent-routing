#!/usr/bin/env python3
"""dwin/gen_dw.py (copy of faith/gen_wt.py that KEEPS the source S/R and, with slack<=0, the source B/C_smith)\nfaith/gen_wt.py: windowed-tight (#9/#22) copy with a hidden reference order.
Agents (q, o, pin, pout) and L from SRC; reference order = Smith rank + N(0, noise*n) (noise<0: random permutation);
windows [pos-x, pos+y], x,y ~ U[0, hw*n] on a share wf; B = slack*C_smith (raised to cost(ref)*1.001 if needed);
precedence: mn*n pairs along ref (span .2n); chains: ref order (mode ref) or a random permutation (mode rand) cut into
nch pieces, chain links S~U[ps0,ps1], R~U[0,rmaxp]; other pairs S~U[lb,lt], R~U[0,1].
usage: gen_wt.py SRC OUT seed slack wf hw noise mn mode nch [ps0 ps1 rmaxp lb lt EG ECL]
(edges on Smith ranks: one chain of ECL*n edges with gaps U[1,6], rest single edges with gap U[1,EG*n]; ref = topological order by noisy Smith key)"""
import sys, numpy as np
a=sys.argv
src,out,seed=a[1],a[2],int(a[3]);slack,wf,hw,noise=map(float,a[4:8]);mn=float(a[8]);mode=a[9];nch=int(a[10])
ps0,ps1,rmaxp,lb,lt,EG,ECL=[float(x) for x in (a[11:18]+['80','100','.18','22','78','.1','.12'][len(a[11:18]):])]
t=open(src).read().split();n=int(t[0]);L=int(t[1])
ag=np.array(t[3:3+4*n],float).reshape(n,4)
q=t[3:3+4*n:4];o=ag[:,1].astype(np.int64);pin=ag[:,2].astype(np.int64);pout=ag[:,3].astype(np.int64)
rng=np.random.default_rng(seed)
def pc(order):
    oo=o[order];T=L+np.concatenate(([0],np.cumsum(oo)[:-1]));return float((pin[order]*T).sum()+(pout[order]*oo).sum())
sm=np.argsort(o/pin,kind='stable');cs=pc(sm);rk=np.empty(n,int);rk[sm]=np.arange(n)
# edges on Smith ranks (agree with Smith): chains, per-chain max gap U[2,EG*n], chain length U[1,ECL*n] edges
edges=set();m=int(mn*n);G=max(2,int(EG*n));CL=max(1,int(ECL*n))
i=int(rng.integers(0,max(1,n-6*CL)))
for _ in range(min(CL,m)):
    j=i+int(rng.integers(1,7))
    if j>=n:break
    edges.add((int(sm[i]),int(sm[j])));i=j
guard=0
while len(edges)<m and guard<100000:
    guard+=1;i=int(rng.integers(0,n-1));j=i+int(rng.integers(1,G+1))
    if j<n: edges.add((int(sm[i]),int(sm[j])))
# reference order = topological order by noisy Smith key (noise<0: random key)
key=rng.random(n)*n if noise<0 else rk+rng.normal(0,noise*n,n)
import heapq
outs=[[] for _ in range(n)];indeg=[0]*n
for u,v in edges: outs[u].append(v);indeg[v]+=1
h=[(key[i],i) for i in range(n) if indeg[i]==0];heapq.heapify(h);ref=[]
while h:
    _,u=heapq.heappop(h);ref.append(u)
    for v in outs[u]:
        indeg[v]-=1
        if indeg[v]==0: heapq.heappush(h,(key[v],v))
ref=np.array(ref);assert len(ref)==n
pos=np.empty(n,int);pos[ref]=np.arange(n);cr=pc(ref)
B0=int(t[2]);slack=slack if slack>0 else B0/cs
B=int(max(slack*cs,cr*1.001))
l=np.zeros(n,int);r=np.full(n,n-1)
w=rng.random(n)<wf;H=max(1,int(hw*n))
x=rng.integers(0,H+1,n);y=rng.integers(0,H+1,n)
l[w]=np.maximum(0,pos[w]-x[w]);r[w]=np.minimum(n-1,pos[w]+y[w])
corder=ref if mode=='ref' else rng.permutation(n)
cuts=set(rng.choice(np.arange(1,n),nch-1,replace=False).tolist())
S=np.array(t[3+4*n:3+5*n*n//n*0+4*n+n*n],float).reshape(n,n);R=np.array(t[3+4*n+n*n:3+4*n+2*n*n],float).reshape(n,n)
np.fill_diagonal(S,0);np.fill_diagonal(R,0)
perm=rng.permutation(n);inv=np.empty(n,int);inv[perm]=np.arange(n)
with open(out,'w') as f:
    f.write(f"{n} {L} {B}\n")
    for k in range(n):
        i=perm[k];f.write(f"{q[i]} {o[i]} {pin[i]} {pout[i]}\n")
    for M in (S,R):
        for k in range(n): f.write(' '.join('%.3f'%v for v in M[perm[k]][perm])+'\n')
    f.write(f"{len(edges)}\n")
    for (u,v) in sorted(edges): f.write(f"{inv[u]+1} {inv[v]+1}\n")
    for k in range(n): f.write(f"{l[perm[k]]+1} {r[perm[k]]+1}\n")
print(out,'n',n,'B/Cs %.4f'%(B/cs),'ref/Cs %.4f'%(cr/cs),'m',len(edges))
