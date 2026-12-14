import sys,numpy as np
for fn in sys.argv[1:]:
    t=open(fn).read().split();n=int(t[0]);p=3+4*n+2*n*n;m=int(t[p]);p+=1+2*m
    lr=np.array(t[p:p+2*n],int).reshape(n,2);w=(lr[:,0]>1)|(lr[:,1]<n)
    wid=(lr[:,1]-lr[:,0]+1)[w]
    print('%-40s n %3d m %4d cov %.2f meanw/n %.3f'%(fn.split('/')[-2]+'/'+fn.split('/')[-1],n,m,w.mean(),(wid.mean()/n) if w.any() else 1))
