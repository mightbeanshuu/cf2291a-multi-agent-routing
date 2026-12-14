import sys,numpy as np
for f in sys.argv[1:]:
    t=open(f).read().split();n=int(t[0]);B=float(t[2]);i=3+4*n
    A=np.array(t[3:i],float).reshape(n,4);S=np.array(t[i:i+n*n],float).reshape(n,n);R=np.array(t[i+n*n:i+2*n*n],float).reshape(n,n)
    m=int(t[i+2*n*n]);w=np.array(t[i+2*n*n+1+2*m:i+2*n*n+1+2*m+2*n],float).reshape(n,2)
    od=~np.eye(n,dtype=bool);s=S[od]
    sym=np.corrcoef(S[np.triu_indices(n,1)],S.T[np.triu_indices(n,1)])[0,1]
    o,p=A[:,1],A[:,2];sm=np.argsort(o/p);T=float(t[1])+np.concatenate(([0],np.cumsum(o[sm])[:-1]));cs=(p[sm]*T).sum()+(A[:,3]*o).sum()
    print(f.split('/')[-1],'n',n,'m',m,'Q',A[:,0].sum().round(),'S>=50 %.3f'%(s>=50).mean(),'S>=90 %.3f'%(s>=90).mean(),'meanS %.1f'%s.mean(),'sym %.2f'%sym,'Rmean %.2f'%R[od].mean(),'slack %.3f'%(B/cs),'win %.2f'%((w[:,1]-w[:,0])<n-1).mean())
