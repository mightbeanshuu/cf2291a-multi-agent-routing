import sys, numpy as np
from scipy.optimize import linear_sum_assignment
exec(open(__file__.replace('ana4.py','ana.py')).read().split("f=sys.argv[1]")[0])
n,L0,B,A,S,R,E,W=load(sys.argv[1]); kr=float(sys.argv[2])
Q,O,pin,pout=A.T
order=np.argsort(O/pin,kind='stable'); rk=np.empty(n,int); rk[order]=np.arange(n)
V=S-kr*R; np.fill_diagonal(V,-1e6)
D=np.abs(rk[:,None]-rk[None,:])
# add dummy node for path (n+1 x n+1)
for band in [10,20,30,50,75,100,150,450]:
    M=np.where(D<=band,V,-1e6); np.fill_diagonal(M,-1e6)
    M2=np.zeros((n+1,n+1)); M2[:n,:n]=M; M2[n,n]=-1e6
    r,c=linear_sum_assignment(-M2)
    val=M2[r,c].sum()
    # cycles
    succ=dict(zip(r,c)); seen=set(); cyc=0
    for s in range(n+1):
        if s in seen: continue
        cyc+=1; x=s
        while x not in seen: seen.add(x); x=succ[x]
    print("band",band,"assign value/link %.2f"%(val/(n-1)),"cycles",cyc)
