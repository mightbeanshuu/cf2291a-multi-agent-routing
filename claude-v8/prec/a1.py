import sys; sys.path.insert(0,'.'); from inst import *
from functools import cmp_to_key
fn,outf=sys.argv[1],sys.argv[2]
I=load(fn); n=I['n']; O,PI=I['O'],I['PI']
order=[int(x)-1 for x in open(outf).read().split()]
E=I['E']; pred=[[] for _ in range(n)]; succ=[[] for _ in range(n)]
for u,v in E: pred[v].append(u); succ[u].append(v)
sm=sorted(range(n),key=cmp_to_key(lambda a,b: O[a]*PI[b]-O[b]*PI[a])); rk=[0]*n
for i,a in enumerate(sm): rk[a]=i
# depth
dep=[0]*n
import collections
indeg=[len(pred[v]) for v in range(n)]; q=[v for v in range(n) if indeg[v]==0]; top=[]
while q:
    u=q.pop(); top.append(u)
    for v in succ[u]:
        indeg[v]-=1
        if indeg[v]==0: q.append(v)
for u in top:
    for v in succ[u]: dep[v]=max(dep[v],dep[u]+1)
wins=[r-l+1 for l,r in I['lr']]
print('n',n,'m',len(E),'maxdepth',max(dep),'roots',sum(1 for v in range(n) if not pred[v]),'win<n',sum(1 for w in wins if w<n),'minwin',min(wins))
sc=cost(I,sm); oc=cost(I,order); print('smith cost/B %.4f order cost/B %.4f'%(sc/I['B'],oc/I['B']))
# edges agreeing with smith
print('edges agree smith',sum(1 for u,v in E if rk[u]<rk[v]),'/',len(E))
# per-step: rank of chosen among unplaced (smith); # ready; # ready beyond 128 window
placed=[False]*n; npred=[len(pred[v]) for v in range(n)]
pos_unpl=[]; readyc=[]; beyond=[]; scanned_ok=[]
for k,a in enumerate(order):
    unpl=[x for x in sm if not placed[x]]
    idx=unpl.index(a); pos_unpl.append(idx)
    ready=[i for i,x in enumerate(unpl) if npred[x]==0 and I['lr'][x][0]<=k]
    readyc.append(len(ready)); beyond.append(sum(1 for i in ready if i>=128))
    placed[a]=True
    for v in succ[a]: npred[v]-=1
import statistics
print('chosen idx among unplaced: mean %.1f max %d  >=128: %d'%(statistics.mean(pos_unpl),max(pos_unpl),sum(1 for x in pos_unpl if x>=128)))
print('ready per step mean %.1f; ready beyond 128 mean %.1f; ready within 128 mean %.1f'%(statistics.mean(readyc),statistics.mean(beyond),statistics.mean([r-b for r,b in zip(readyc,beyond)])))
hist=[0]*8
for x in pos_unpl: hist[min(7,x//16)]+=1
print('idx hist by 16:',hist)
