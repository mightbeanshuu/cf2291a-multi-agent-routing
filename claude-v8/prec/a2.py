import sys; sys.path.insert(0,'.'); from inst import *
import statistics
fn,outf=sys.argv[1],sys.argv[2]
I=load(fn); n=I['n']; S=I['S']; R=I['R']
order=[int(x)-1 for x in open(outf).read().split()]
pred=[[] for _ in range(n)]; succ=[[] for _ in range(n)]
for u,v in I['E']: pred[v].append(u); succ[u].append(v)
allS=[S[a][b] for a in range(n) for b in range(n) if a!=b]
print('S mean %.1f  frac>=90 %.3f  rowmax mean %.1f'%(statistics.mean(allS),sum(x>=90 for x in allS)/len(allS),statistics.mean(max(S[a][b] for b in range(n) if b!=a) for a in range(n))))
G=sum(S[order[k]][order[k+1]] for k in range(n-1)); Q=sum(I['Q']); print('Q',Q,'G',G,'avg link S %.2f'%(G/(n-1)))
placed=[False]*n; np_=[len(pred[v]) for v in range(n)]
gaps=[];readymax=[]; ch=[]
for k in range(n-1):
    a=order[k]; placed[a]=True
    for v in succ[a]: np_[v]-=1
    ready=[x for x in range(n) if not placed[x] and np_[x]==0 and I['lr'][x][0]<=k+1]
    b=order[k+1]; mx=max(S[a][x] for x in ready)
    readymax.append(mx); ch.append(S[a][b]); gaps.append(mx-S[a][b])
print('ready-max S mean %.2f chosen %.2f  gap mean %.2f; gap>20: %d'%(statistics.mean(readymax),statistics.mean(ch),statistics.mean(gaps),sum(g>20 for g in gaps)))
hist=[0]*11
for c in ch: hist[min(10,int(c//10))]+=1
print('chosen S hist by 10:',hist)
# decile of position avg S
for d in range(10):
    seg=ch[d*len(ch)//10:(d+1)*len(ch)//10]; print('dec',d,'%.1f'%statistics.mean(seg),end='; ')
print()
