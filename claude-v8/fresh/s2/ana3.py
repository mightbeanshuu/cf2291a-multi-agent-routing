import sys, numpy as np
exec(open(__file__.replace('ana3.py','ana.py')).read().split("f=sys.argv[1]")[0])
n,L0,B,A,S,R,E,W=load(sys.argv[1]); off=~np.eye(n,dtype=bool)
print(np.histogram(S[off],bins=[0,0.001,10,20,30,40,50,60,70,80,90,99.99,100.01])[0]/(n*(n-1)))
# symmetric part
M=(S+S.T)/2
# check block structure: cluster with threshold on M>=50 graph components
th=float(sys.argv[2]) if len(sys.argv)>2 else 50
adj=(M>=th)&off
deg=adj.sum(1); print("deg M>=%g"%th, np.percentile(deg,[5,25,50,75,95]))
# transitivity
a=adj.astype(float); tri=(a@a*a).sum(); wedges=(deg*(deg-1)).sum(); print("clustering coef",tri/wedges, "density",adj.mean())
# spectral-ish: leading eigenvalues of M
w=np.linalg.eigvalsh(M); print("top eig",np.round(w[-12:][::-1],0))
# S==0 pattern symmetric?
z=(S==0)&off; print("P(Sji=0|Sij=0)", (z&z.T).sum()/z.sum(), "P(S=0)",z.mean())
# R corr
print("corr R_ij R_ji", np.corrcoef(R[off],R.T[off])[0,1])
