#!/usr/bin/env python3
# ana.py INST OUT : structure of an order in chain space (PAV blocks, Smith displacement, windows)
import sys,math
def rd(p):
    t=open(p).read().split();it=iter(t)
    n=int(next(it));L=int(next(it));B=int(next(it))
    q=[];o=[];pi=[];po=[]
    for i in range(n):
        q.append(float(next(it)));o.append(int(next(it)));pi.append(int(next(it)));po.append(int(next(it)))
    S=[[float(next(it)) for j in range(n)] for i in range(n)]
    R=[[float(next(it)) for j in range(n)] for i in range(n)]
    m=int(next(it));E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    W=[(int(next(it)),int(next(it))) for _ in range(n)]
    return n,L,B,q,o,pi,po,S,R,E,W
n,L,B,q,o,pi,po,S,R,E,W=rd(sys.argv[1])
perm=[int(x)-1 for x in open(sys.argv[2]).read().split()]
Q=sum(q);G=sum(S[perm[k]][perm[k+1]] for k in range(n-1));Er=sum(R[perm[k]][perm[k+1]] for k in range(n-1))
ctx=L;C=0
for a in perm: C+=pi[a]*ctx+po[a]*o[a]; ctx+=o[a]
sm=sorted(range(n),key=lambda a:o[a]/pi[a] if pi[a] else 1e18)
ctx=L;Cs=0
for a in sm: Cs+=pi[a]*ctx+po[a]*o[a]; ctx+=o[a]
print('n=%d m=%d Q=%.1f G=%.1f E=%.1f C/B=%.4f smithC/B=%.4f lam=(Q+G)/B*1e6=%.3f riskw=%.1f'%(n,len(E),Q,G,Er,C/B,Cs/B,(Q+G)/B*1e6,0.002*(Q+G)))
wid=[W[a][1]-W[a][0]+1 for a in range(n)]
print('window width: min %d med %d mean %.1f; full-width %d'%(min(wid),sorted(wid)[n//2],sum(wid)/n,sum(w>=n for w in wid)))
rk={a:i for i,a in enumerate(sm)};disp=[abs(k-rk[a]) for k,a in enumerate(perm)]
print('smith displacement: mean %.1f med %d max %d'%(sum(disp)/n,sorted(disp)[n//2],max(disp)))
# PAV
bl=[]
for a in perm:
    bl.append([o[a],pi[a],1])
    while len(bl)>1 and bl[-2][0]*bl[-1][1]>bl[-1][0]*bl[-2][1]:
        x=bl.pop();bl[-1][0]+=x[0];bl[-1][1]+=x[1];bl[-1][2]+=x[2]
sz=sorted(b[2] for b in bl)
print('PAV blocks %d; sizes max %d med %d; singletons %d'%(len(bl),sz[-1],sz[len(sz)//2],sum(s==1 for s in sz)))
lam=(Q+G)/B
w=[S[perm[k]][perm[k+1]]-0.002*(Q+G)*R[perm[k]][perm[k+1]] for k in range(n-1)]
print('link W mean %.2f'%(sum(w)/len(w)))
# rank of each chosen link among out-partners by W
ranks=[]
for k in range(n-1):
    a=perm[k];b=perm[k+1];wa=S[a][b]-0.002*(Q+G)*R[a][b]
    ranks.append(sum(1 for j in range(n) if j!=a and S[a][j]-0.002*(Q+G)*R[a][j]>wa))
rs=sorted(ranks);print('out-rank of chosen links: med %d p90 %d p99 %d max %d; within top8 %.2f top16 %.2f'%(rs[len(rs)//2],rs[int(.9*len(rs))],rs[int(.99*len(rs))],rs[-1],sum(r<8 for r in rs)/len(rs),sum(r<16 for r in rs)/len(rs)))
