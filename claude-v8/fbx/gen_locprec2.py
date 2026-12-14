#!/usr/bin/env python3
"""gen_locprec2.py SRC.in DST.in M_PER_N [seed] [maxdiff_frac] [target_agree]
(fbx copy: edges that disagree with Smith order are thinned by rejection so that the agreement hits target_agree, default 0.90;
 orientation still comes from the feasible reference order, so the instance stays feasible.)
Replace the precedence edges of a mirror instance by LOCAL ones, as probe31 measured on the judge
(mean |Smith-rank difference| = 0.10-0.14 n, 85-95 % of edges agree with Smith order; uniform random pairs give 0.33 n).
Edges are oriented by an independent feasible near-Smith order p': the solver's answer on the same instance with S and R reshuffled,
so they are consistent with the windows but unrelated to the real link values."""
import sys,random,subprocess,os,tempfile
src,dst,mr=sys.argv[1],sys.argv[2],float(sys.argv[3]);seed=int(sys.argv[4]) if len(sys.argv)>4 else 1;mf=float(sys.argv[5]) if len(sys.argv)>5 else 0.25;ta=float(sys.argv[6]) if len(sys.argv)>6 else 0.90
rng=random.Random(seed)
T=open(src).read().split();n=int(T[0]);head=T[:3];ag=[T[3+4*i:7+4*i] for i in range(n)]
p=3+4*n;S=T[p:p+n*n];R=T[p+n*n:p+2*n*n];q=p+2*n*n;m0=int(T[q]);win=T[q+1+2*m0:q+1+2*m0+2*n]
def write(path,S,R,edges):
    L=[' '.join(head)]+[' '.join(a) for a in ag]
    L+=[' '.join(S[i*n:(i+1)*n]) for i in range(n)]+[' '.join(R[i*n:(i+1)*n]) for i in range(n)]
    L+=[str(len(edges))]+['%d %d'%(u+1,v+1) for u,v in edges]+[win[2*i]+' '+win[2*i+1] for i in range(n)]
    open(path,'w').write('\n'.join(L)+'\n')
# reshuffled copy: permute agent labels inside the link matrices only
perm=list(range(n));rng.shuffle(perm)
S2=[S[perm[i]*n+perm[j]] for i in range(n) for j in range(n)];R2=[R[perm[i]*n+perm[j]] for i in range(n) for j in range(n)]
tmp=tempfile.mkdtemp();write(tmp+'/x.in',S2,R2,[])
root='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
out=subprocess.run([root+'/claude-v8/v14k'],stdin=open(tmp+'/x.in'),capture_output=True,text=True,env=dict(os.environ,ROUTE_SECONDS='2')).stdout.split()
pp=[int(x)-1 for x in out[:n]];assert sorted(pp)==list(range(n)),'solver gave no order'
pos=[0]*n
for k,u in enumerate(pp):pos[u]=k
o=[float(a[1]) for a in ag];pin=[float(a[2]) for a in ag];sm=sorted(range(n),key=lambda u:(o[u]/pin[u],u));rk=[0]*n
for k,u in enumerate(sm):rk[u]=k
M=int(round(mr*n));D=max(2,int(mf*n));edges=set();tries=0
def cand():
    u=rng.randrange(n);d=rng.randrange(1,D+1);r2=rk[u]+(d if rng.random()<.5 else -d)
    if r2<0 or r2>=n:return None
    v=sm[r2];return (u,v) if pos[u]<pos[v] else (v,u)
pool=[c for c in (cand() for _ in range(4000)) if c];a0=sum(1 for a,b in pool if rk[a]<rk[b])/len(pool)
qacc=1.0 if a0>=ta else (a0/(1-a0))*((1-ta)/ta)
while len(edges)<M and tries<400*M+1000:
    tries+=1;c=cand()
    if c is None:continue
    if rk[c[0]]>rk[c[1]] and rng.random()>qacc:continue
    edges.add(c)
edges=sorted(edges);write(dst,S,R,edges)
agree=sum(1 for a,b in edges if rk[a]<rk[b])/max(1,len(edges));md=sum(abs(rk[a]-rk[b]) for a,b in edges)/max(1,len(edges))/n
print('%s n=%d m=%d (%.2f n) agree with Smith %.0f%% (raw %.0f%%) mean|rank diff| %.3f n'%(os.path.basename(dst),n,len(edges),len(edges)/n,100*agree,100*a0,md))
