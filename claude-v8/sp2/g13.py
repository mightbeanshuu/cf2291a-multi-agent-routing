# g13.py SRC OUT seed sigma : replace S,R of SRC by S~U[0,100] (3 dp), R=clip(S/100+N(0,sigma),0,1); keep the rest
import sys,numpy as np
src,out,seed,sg=sys.argv[1],sys.argv[2],int(sys.argv[3]),float(sys.argv[4])
t=open(src).read().split();n=int(t[0]);rng=np.random.default_rng(seed)
S=np.round(rng.uniform(0,100,(n,n)),3);R=np.round(np.clip(S/100+rng.normal(0,sg,(n,n)),0,1),3)
np.fill_diagonal(S,0);np.fill_diagonal(R,0)
p=3+4*n
t[p:p+n*n]=['%.3f'%x for x in S.ravel()];t[p+n*n:p+2*n*n]=['%.3f'%x for x in R.ravel()]
open(out,'w').write(t[0]+' '+t[1]+' '+t[2]+'\n'+' '.join(t[3:])+'\n')
