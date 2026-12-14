# decomp.py: per mirror test, split champion score into synergy / cost / risk shortfalls vs ideal
import sys,math,numpy as np
GM={l.split()[0]:float(l.split()[1]) for l in open('/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/claude-v8/loc/gmax.txt')}
R='/Users/mac/Desktop/codeforces-2291A-multi-agent-routing'
def read(f):
    t=open(f).read().split();p=0
    def nx():
        nonlocal p;p+=1;return t[p-1]
    n=int(nx());L0=int(nx());B=int(nx())
    Q=np.zeros(n);O=np.zeros(n);pin=np.zeros(n);pout=np.zeros(n)
    for i in range(n):Q[i]=float(nx());O[i]=int(nx());pin[i]=int(nx());pout[i]=int(nx())
    S=np.array([float(nx()) for _ in range(n*n)]).reshape(n,n)
    Rm=np.array([float(nx()) for _ in range(n*n)]).reshape(n,n)
    m=int(nx());E=[(int(nx())-1,int(nx())-1) for _ in range(m)]
    W=[(int(nx()),int(nx())) for _ in range(n)]
    return n,L0,B,Q,O,pin,pout,S,Rm,m,W
def cost(order,L0,O,pin,pout):
    T=L0;c=0
    for a in order:c+=pin[a]*T+pout[a]*O[a];T+=O[a]
    return c
print("test  n    pts    G/(100(n-1)) Gmax/..  C/B   Csm/B  .002E | shortfall pts: syn  cost  risk | m  win%")
tot=[0,0,0]
for i in range(1,26):
    f=f'{R}/benchmarks/mirror7/t{i:02d}.in'
    n,L0,B,Q,O,pin,pout,S,Rm,m,W=read(f)
    order=[int(x)-1 for x in open(f'{R}/claude-v8/loc/out/t{i:02d}.out').read().split()]
    G=sum(S[order[k],order[k+1]] for k in range(n-1));E=sum(Rm[order[k],order[k+1]] for k in range(n-1))
    C=cost(order,L0,O,pin,pout);Qs=Q.sum();U=Qs+100*(n-1)
    P=100*(Qs+G)/U*math.exp(-C/B)*math.exp(-.002*E)
    sm=sorted(range(n),key=lambda a:O[a]/pin[a]);Csm=cost(sm,L0,O,pin,pout)
    # Gmax: path relaxation as assignment with a dummy node (n+1 x n+1)
    Gmax=GM[f'{i:02d}']
    dG=math.log((Qs+Gmax)/(Qs+G));dC=(C-Csm)/B;dE=.002*E
    win=sum(1 for l,rr in W if rr-l<n-1)/n
    ps=[P*(math.exp(x)-1) for x in (dG,dC,dE)]
    for k in range(3):tot[k]+=ps[k]
    print(f"t{i:02d} {n:4d} {P:6.2f}   {G/(100*(n-1)):.3f}      {Gmax/(100*(n-1)):.3f}   {C/B:.3f} {Csm/B:.3f} {dE:.3f} |  {ps[0]:5.2f} {ps[1]:5.2f} {ps[2]:5.2f} | {m:4d} {100*win:3.0f}")
print("TOTAL shortfall pts (loose, separate ideals): syn %.1f cost %.1f risk %.1f"%tuple(tot))
