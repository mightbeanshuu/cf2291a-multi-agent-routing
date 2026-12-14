#!/usr/bin/env python3
# stats.py INST ORD... : G/(n-1), E/(n-1), C/B, weak links, components of log score
import sys,numpy as np,math
inst=sys.argv[1]
t=open(inst).read().split();n=int(t[0]);L=int(t[1]);B=int(t[2]);p=3
q=np.zeros(n);o=np.zeros(n);pin=np.zeros(n);pout=np.zeros(n)
for i in range(n):q[i],o[i],pin[i],pout[i]=map(float,t[p:p+4]);p+=4
S=np.array(t[p:p+n*n],float).reshape(n,n);p+=n*n
R=np.array(t[p:p+n*n],float).reshape(n,n);p+=n*n
sm=sorted(range(n),key=lambda a:(o[a]/pin[a],a))
def cost(ordr):
    T=L;C=0
    for a in ordr:C+=pin[a]*T+pout[a]*o[a];T+=o[a]
    return C
Cs=cost(sm)
for f in sys.argv[2:]:
    od=[int(x)-1 for x in open(f).read().split()][:n]
    G=sum(S[od[k-1],od[k]] for k in range(1,n));E=sum(R[od[k-1],od[k]] for k in range(1,n));C=cost(od)
    Q=q.sum();sc=math.log(Q+G)-C/B-.002*E
    weak=sum(S[od[k-1],od[k]]<50 for k in range(1,n))
    print('%-60s S/l %.2f R/l %.4f C/B %.4f regret/B %.4f weak %d  logobj %.5f'%(f[-60:],G/(n-1),E/(n-1),C/B,(C-Cs)/B,weak,sc))
