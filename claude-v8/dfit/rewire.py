# rewire.py SRC OUT seed mode : replace edges of SRC by m=n/4 edges; mode 'win' = targets are windowed agents, 'rand' = random targets
import sys,numpy as np
src,out,seed,mode=sys.argv[1],sys.argv[2],int(sys.argv[3]),sys.argv[4]
t=open(src).read().split();n=int(t[0]);rng=np.random.default_rng(seed)
p=3+4*n+2*n*n; m=int(t[p]); body=t[:p]; win=t[p+1+2*m:p+1+2*m+2*n]
ag=np.array(t[3:3+4*n],float).reshape(n,4);o=ag[:,1];pin=ag[:,2]
sm=np.argsort(o/pin,kind='stable');rk=np.empty(n,int);rk[sm]=np.arange(n)
l=np.array(win[0::2],int)-1;r=np.array(win[1::2],int)-1
W=np.where((l>0)|(r<n-1))[0]
E=set();M=int(float(sys.argv[5]) * n) if len(sys.argv)>5 else n//4;g=0
while len(E)<M and g<100000:
    g+=1
    v=int(rng.choice(W)) if mode=='win' else int(rng.integers(n))
    d=int(rng.integers(1,int(.24*n)))
    agree=rng.random()<.9
    ru=rk[v]-d if agree else rk[v]+d
    if not(0<=ru<n):continue
    u=int(sm[ru])
    # keep feasibility simple: u must be able to precede v given windows
    if l[u]>r[v]-1:continue
    if (v,u) in E:continue
    E.add((u,v))
# reject cycles by topological check
import collections
adj=collections.defaultdict(list);deg=[0]*n
for u,v in E: adj[u].append(v);deg[v]+=1
q=[i for i in range(n) if deg[i]==0];c=0
while q:
    x=q.pop();c+=1
    for y in adj[x]:
        deg[y]-=1
        if deg[y]==0:q.append(y)
assert c==n,'cycle'
with open(out,'w') as f:
    f.write(' '.join(body[:3])+'\n'+' '.join(body[3:])+'\n'+str(len(E))+'\n')
    for u,v in E: f.write(f"{u+1} {v+1}\n")
    f.write(' '.join(win)+'\n')
