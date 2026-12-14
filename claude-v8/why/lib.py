import sys, numpy as np
from functools import cmp_to_key
class Inst:
    def __init__(s, path):
        t=open(path).read().split(); n=int(t[0]); s.n=n; s.L0=float(t[1]); s.B=float(t[2])
        A=np.array(t[3:3+4*n],float).reshape(n,4); s.Q=A[:,0].sum(); s.o=A[:,1]; s.pin=A[:,2]; s.pout=A[:,3]
        s.S=np.array(t[3+4*n:3+4*n+n*n],float).reshape(n,n); s.R=np.array(t[3+4*n+n*n:3+4*n+2*n*n],float).reshape(n,n)
        o,pin=s.o,s.pin
        s.sm=sorted(range(n),key=cmp_to_key(lambda a,b:-1 if o[a]*pin[b]<o[b]*pin[a] else (1 if o[a]*pin[b]>o[b]*pin[a] else 0)))
        s.rk=np.zeros(n,int)
        for i,a in enumerate(s.sm): s.rk[a]=i
        s.fixed=(s.pout*s.o).sum()+s.L0*s.pin.sum()
        s.U=s.Q+100*(n-1)
        s.Csm=s.cost(s.sm)
    def cost(s,p):
        p=np.asarray(p); T=np.concatenate([[0],np.cumsum(s.o[p])[:-1]])
        return (s.pin[p]*T).sum()+s.fixed
    def stats(s,p):
        p=np.asarray(p); G=s.S[p[:-1],p[1:]].sum(); E=s.R[p[:-1],p[1:]].sum(); C=s.cost(p)
        obj=np.log(s.Q+G)-C/s.B-0.002*E
        pts=100*(s.Q+G)/s.U*np.exp(-C/s.B)*np.exp(-0.002*E)
        return dict(G=G,E=E,C=C,obj=obj,pts=pts,Sl=G/(s.n-1),Rl=E/(s.n-1),reg=(C-s.Csm)/s.B,disp=np.abs(s.rk[p]-np.arange(s.n)).mean())
def rd(path): return [int(x)-1 for x in open(path).read().split()]
def links(p): return set(zip(p[:-1],p[1:]))
if __name__=="__main__":
    I=Inst(sys.argv[1])
    print("n %d Q %.0f CsmB %.4f"%(I.n,I.Q,I.Csm/I.B))
    ps=[rd(f) for f in sys.argv[2:]]
    for f,p in zip(sys.argv[2:],ps):
        d=I.stats(p); print("%-28s pts %.4f S/l %.3f R/l %.4f reg %.5f disp %.1f lam %.1f"%(f.split('/')[-1],d['pts'],d['Sl'],d['Rl'],d['reg'],d['disp'],0.002*(I.Q+d['G'])))
    if len(ps)>1:
        L=[links(p) for p in ps]
        print("link overlap with first:", [len(L[0]&l) for l in L[1:]])
