import numpy as np,sys
inst,orders=sys.argv[1],sys.argv[2:]
t=open(inst).read().split()
n=int(t[0]); i=3+4*n
S=np.array(t[i:i+n*n],float).reshape(n,n); R=np.array(t[i+n*n:i+2*n*n],float).reshape(n,n)
Q=sum(float(t[3+4*k]) for k in range(n))
O=np.array([float(t[3+4*k+1]) for k in range(n)]);P=np.array([float(t[3+4*k+2]) for k in range(n)])
W=S-0.002*(Q+80*(n-1))*R
np.fill_diagonal(W,-1e9)
rs=np.argsort(-W,1); rkS=np.empty_like(rs)
for u in range(n): rkS[u,rs[u]]=np.arange(n)
rc=np.argsort(-W,0); rkP=np.empty_like(rc)
for v in range(n): rkP[rc[:,v],v]=np.arange(n)
smith=np.argsort(O/P,kind='stable'); srk=np.empty(n,int); srk[smith]=np.arange(n)
for f in orders:
    o=[int(x)-1 for x in open(f).read().split()]
    a=np.array(o[:-1]);b=np.array(o[1:])
    rr=rkS[a,b]; rp=rkP[a,b]; m=np.minimum(rr,rp)
    print(f.split('/')[-1][:30], 'W/link %.2f'%W[a,b].mean(), 'succ-rank<8 %.2f'%(rr<8).mean(),'min(succ,pred)<8 %.2f'%(m<8).mean(),'<3 %.2f'%(m<3).mean(),'median %d'%np.median(m),'p90 %d'%np.percentile(m,90), 'rankgap med %d'%np.median(abs(srk[a]-srk[b])))
