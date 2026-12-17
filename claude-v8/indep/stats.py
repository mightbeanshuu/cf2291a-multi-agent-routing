import sys, numpy as np
def load(p):
    t=open(p).read().split(); i=0
    def nx():
        nonlocal i; i+=1; return t[i-1]
    n=int(nx()); L=int(nx()); B=int(nx())
    A=np.array([[float(nx()) for _ in range(4)] for _ in range(n)])
    S=np.array([float(nx()) for _ in range(n*n)]).reshape(n,n)
    R=np.array([float(nx()) for _ in range(n*n)]).reshape(n,n)
    m=int(nx()); E=[(int(nx()),int(nx())) for _ in range(m)]
    W=np.array([[int(nx()),int(nx())] for _ in range(n)])
    return n,L,B,A,S,R,E,W
for line in open('list.txt'):
    fam,name,p=line.split()
    n,L,B,A,S,R,E,W=load(p)
    Q=A[:,0].sum(); O=A[:,1]; pin=A[:,2]; pout=A[:,3]
    # smith order min cost (ignoring constraints)
    def cost(order):
        c=0; t=L
        for u in order:
            c+=pin[u]*t+pout[u]*O[u]; t+=O[u]
        return c
    sm=sorted(range(n),key=lambda u:O[u]/pin[u]); cmin=cost(sm); cmax=cost(sm[::-1])
    off=~np.eye(n,dtype=bool)
    s=S[off]; r=R[off]
    rowmax=np.where(off,S,-1).max(1).mean()
    win=(W[:,1]-W[:,0]).mean()
    print(f"{fam:6s} {name:20s} n={n:3d} m={len(E):4d} win={win:6.1f} Q/n={Q/n:5.1f} Smean={s.mean():5.1f} S>=90:{(s>=90).mean():.3f} rowmax={rowmax:5.1f} corrSR={np.corrcoef(s,r)[0,1]:+.2f} sym={np.corrcoef(S[np.triu_indices(n,1)],S.T[np.triu_indices(n,1)])[0,1]:+.2f} cmin/B={cmin/B:.3f} cmax/B={cmax/B:.3f}")
