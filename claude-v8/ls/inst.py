import numpy as np
def load(fn):
    t=open(fn).read().split();n=int(t[0]);L=int(t[1]);B=int(t[2]);p=3
    A=np.array([[float(x) for x in t[p+4*i:p+4*i+4]] for i in range(n)]);p+=4*n
    S=np.array(t[p:p+n*n],dtype=float).reshape(n,n);p+=n*n
    R=np.array(t[p:p+n*n],dtype=float).reshape(n,n);p+=n*n
    m=int(t[p]);p+=1;E=[(int(t[p+2*i])-1,int(t[p+2*i+1])-1) for i in range(m)];p+=2*m
    W=np.array([[int(t[p+2*i]),int(t[p+2*i+1])] for i in range(n)])
    return dict(n=n,L=L,B=B,Q=A[:,0],O=A[:,1].astype(np.int64),pin=A[:,2].astype(np.int64),pout=A[:,3].astype(np.int64),S=S,R=R,E=E,W=W)
def readout(fn): return [int(x)-1 for x in open(fn).read().split()]
