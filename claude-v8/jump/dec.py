import sys,math
import numpy as np
def load(f):
    t=open(f).read().split(); p=0
    def nx():
        nonlocal p; p+=1; return t[p-1]
    n=int(nx());L=int(nx());B=int(nx())
    a=np.array([[float(nx()) for _ in range(4)] for _ in range(n)])
    S=np.array([float(nx()) for _ in range(n*n)]).reshape(n,n);R=np.array([float(nx()) for _ in range(n*n)]).reshape(n,n)
    return n,L,B,a,S,R
inp,out=sys.argv[1],sys.argv[2]
n,L,B,a,S,R=load(inp); q,o,pi,po=a.T
ordr=[int(x)-1 for x in open(out).read().split()]
T=L;C=0
for i in ordr: C+=pi[i]*T+po[i]*o[i]; T+=o[i]
G=sum(S[ordr[k],ordr[k+1]] for k in range(n-1)); E=sum(R[ordr[k],ordr[k+1]] for k in range(n-1))
sm=sorted(range(n),key=lambda i:o[i]/pi[i]); T=L;Cs=0
for i in sm: Cs+=pi[i]*T+po[i]*o[i]; T+=o[i]
Q=q.sum();U=Q+100*(n-1)
sc=100*(Q+G)/U*math.exp(-C/B)*math.exp(-0.002*E)
off=~np.eye(n,dtype=bool)
print(f"n {n} Q {Q:.0f} G {G:.0f} (avgS {G/(n-1):.1f}, rowmax-mean {S.max(1).mean():.1f}) C/B {C/B:.4f} Cs/B {Cs/B:.4f} E {E:.1f} (avgR/link {E/(n-1):.3f}, Rmean {R[off].mean():.3f}, R0 share {(R[off]==0).mean():.2f}) score {sc:.4f}")
print(f"  loss: cost {100*(1-math.exp(-C/B)):.1f}%  smith-part {100*(1-math.exp(-Cs/B)):.1f}%  risk {100*(1-math.exp(-0.002*E)):.2f}%  G/(U-Q) {G/(U-Q):.3f}  (Q+G)/U {(Q+G)/U:.3f}")
