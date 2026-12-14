import sys,numpy as np
from inst import *
I=load(sys.argv[1]);p=readout(sys.argv[2]);n=I['n']
S,R,O,pin=I['S'],I['R'],I['O'],I['pin']
QG=I['Q'].sum()+sum(S[p[k],p[k+1]] for k in range(n-1))
w=[S[p[k],p[k+1]]-0.002*QG*R[p[k],p[k+1]] for k in range(n-1)]
rho=O/pin; rank=np.argsort(np.argsort(rho,kind='stable'))
dev=[abs(k-rank[p[k]]) for k in range(n)]
# cost regret attribution: per agent, inversions
pos=np.empty(n,int);pos[p]=np.arange(n)
B=I['B']
reg=np.zeros(n)
for a in range(n):
  for b in range(n):
    if pos[a]<pos[b] and O[a]*pin[b]>O[b]*pin[a]:
      c=(O[a]*pin[b]-O[b]*pin[a])/B; reg[a]+=c/2; reg[b]+=c/2
D=10
for d in range(D):
  lo,hi=d*n//D,(d+1)*n//D
  print('dec%d S %.1f R %.3f w %.1f dev %.1f reg%% %.3f'%(d,np.mean([S[p[k],p[k+1]] for k in range(lo,min(hi,n-1))]),np.mean([R[p[k],p[k+1]] for k in range(lo,min(hi,n-1))]),np.mean(w[lo:min(hi,n-1)]),np.mean(dev[lo:hi]),100*reg[p[lo:hi]].sum()))
print('S-pt per B%%: %.0f'%(QG/100))
