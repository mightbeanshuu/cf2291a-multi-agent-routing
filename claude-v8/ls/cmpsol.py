import sys,numpy as np
from inst import *
I=load(sys.argv[1]);n=I['n'];S,R,O,pin=I['S'],I['R'],I['O'],I['pin'];B=I['B'];Q=I['Q'].sum()
rho=O/pin; rank=np.argsort(np.argsort(rho,kind='stable'))
for fn in sys.argv[2:]:
  p=readout(fn);G=sum(S[p[k],p[k+1]] for k in range(n-1));E=sum(R[p[k],p[k+1]] for k in range(n-1))
  lam=0.002*(Q+G)
  w=S-lam*R
  # rank of chosen successor in row by w
  rk=[(w[p[k]]>w[p[k],p[k+1]]).sum() for k in range(n-1)]
  gap=[rank[p[k+1]]-rank[p[k]] for k in range(n-1)]
  dev=np.array([k-rank[p[k]] for k in range(n)])
  T=I['L'];C=0
  for k in range(n): C+=pin[p[k]]*T+I['pout'][p[k]]*O[p[k]];T+=O[p[k]]
  srt=np.argsort(rho,kind='stable');T=I['L'];Cs=0
  for k in srt: Cs+=pin[k]*T+I['pout'][k]*O[k];T+=O[k]
  print('%-40s S %.2f R %.4f wmean %.2f regret%% %.3f | succrank med %d p90 %d | gap med %d p10 %d p90 %d neg%% %.0f | |dev| mean %.1f p90 %.0f max %d'%(fn[-40:],G/(n-1),E/(n-1),np.mean([w[p[k],p[k+1]] for k in range(n-1)]),100*(C-Cs)/B,np.median(rk),np.percentile(rk,90),np.median(gap),np.percentile(gap,10),np.percentile(gap,90),100*np.mean(np.array(gap)<0),np.abs(dev).mean(),np.percentile(np.abs(dev),90),np.abs(dev).max()))
