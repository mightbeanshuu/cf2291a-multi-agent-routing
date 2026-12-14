import sys
import numpy as np
for fn in sys.argv[1:]:
    t=open(fn).read().split();n=int(t[0]);p=3
    Q=sum(float(t[p+4*i]) for i in range(n));p+=4*n
    S=np.array(t[p:p+n*n],dtype=float).reshape(n,n);p+=n*n
    R=np.array(t[p:p+n*n],dtype=float).reshape(n,n)
    off=~np.eye(n,dtype=bool)
    hi=(S[off]>=50).sum();iu=np.triu_indices(n,1);sym=np.corrcoef(S[iu],S.T[iu])[0,1]
    path=(hi<.05*n*(n-1) and Q>10*n) or sym>.3
    rowmax=np.where(off,S,-1).max(1);sparse=S[off].mean()<.3*rowmax.mean()
    corr=np.corrcoef(S[off],R[off])[0,1]>.5
    print(fn,n,'pathFam' if path else '', 'sparse' if sparse else '', 'corr' if corr else '', f'sym={sym:.2f}')
