# gen_geo.py SRC.in OUT.in seed sigma tau bg dim : replace S with latent-geometry S (symmetric kernel + asymmetric noise + background)
import sys,numpy as np
src,out,seed=sys.argv[1],sys.argv[2],int(sys.argv[3]);sig,tau,bg,dim=float(sys.argv[4]),float(sys.argv[5]),float(sys.argv[6]),int(sys.argv[7])
rng=np.random.default_rng(seed)
t=open(src).read().split();n=int(t[0]);hdr=t[:3+4*n];i=3+4*n
S=np.array(t[i:i+n*n],dtype=float).reshape(n,n);rest=t[i+n*n:]
nc=int(sys.argv[8]) if len(sys.argv)>8 else 0;spr=float(sys.argv[9]) if len(sys.argv)>9 else .05
if nc>0:
 C=rng.random((nc,dim));X=C[rng.integers(0,nc,n)]+rng.normal(0,spr,(n,dim))
else: X=rng.random((n,dim))
d=np.sqrt(((X[:,None,:]-X[None,:,:])**2).sum(-1))
K=100*np.exp(-(d/sig)**2)
S2=np.clip(K+rng.normal(0,tau,(n,n))+rng.random((n,n))*bg,0,100);np.fill_diagonal(S2,0)
with open(out,'w') as f:
 f.write(' '.join(hdr[:3])+'\n')
 for k in range(n):f.write(' '.join(hdr[3+4*k:7+4*k])+'\n')
 for r in range(n):f.write(' '.join('%.3f'%x for x in S2[r])+'\n')
 f.write(' '.join(rest)+'\n')
