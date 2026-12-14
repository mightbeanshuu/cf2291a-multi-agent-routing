import sys
import numpy as np
for t in sys.argv[1:]:
    f=f"/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks/mirror7/{t}.in"
    tok=open(f).read().split()
    n=int(tok[0]); p=3
    A=np.array(tok[p:p+4*n],dtype=float).reshape(n,4); p+=4*n
    S=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); p+=n*n
    R=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); p+=n*n
    iu=np.triu_indices(n,1)
    cs=np.corrcoef(S[iu],S.T[iu])[0,1]; cr=np.corrcoef(R[iu],R.T[iu])[0,1]
    csr=np.corrcoef(S[iu],R[iu])[0,1]
    hist=np.histogram(S[iu],bins=[0,10,20,40,60,80,90,95,99,100.01])[0]
    ratio=A[:,1]/A[:,2]
    rk=np.argsort(np.argsort(ratio))
    # do high S links connect agents close in Smith rank?
    hi=S>=90
    np.fill_diagonal(hi,False)
    ii,jj=np.nonzero(hi)
    d=np.abs(rk[ii]-rk[jj])
    print(t,"n",n,"symS %.2f symR %.2f corrSR %.2f"%(cs,cr,csr),"hist",hist.tolist(),"n>=90 per row %.1f"%(hi.sum()/n),"median rankdist of S>=90 links",np.median(d) if len(d) else -1, "R mean %.3f"%R.mean())
