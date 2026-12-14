import sys,numpy as np
src,out,g,sd,seed=sys.argv[1],sys.argv[2],float(sys.argv[3]),float(sys.argv[4]),int(sys.argv[5])
t=open(src).read().split();n=int(t[0]);p=3+4*n
S=np.array(t[p:p+n*n],dtype=float).reshape(n,n)
rng=np.random.default_rng(seed)
R=np.clip((S/100)**g+rng.normal(0,sd,(n,n)),0,1);np.fill_diagonal(R,0)
off=~np.eye(n,dtype=bool);s=S[off];r=R[off]
print('corr %.3f  S>=50&R<.2 share %.4f  mean R %.3f'%(np.corrcoef(s,r)[0,1],((s>=50)&(r<.2)).mean(),r.mean()),file=sys.stderr)
rest=t[p+2*n*n:]
with open(out,'w') as f:
    f.write(' '.join(t[:3])+'\n')
    for i in range(n): f.write(' '.join(t[3+4*i:7+4*i])+'\n')
    for i in range(n): f.write(' '.join('%g'%x for x in S[i])+'\n')
    for i in range(n): f.write(' '.join('%.3f'%x for x in R[i])+'\n')
    f.write(' '.join(rest)+'\n')
