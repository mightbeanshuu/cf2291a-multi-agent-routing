import sys
import numpy as np
t=sys.argv[1]
root="/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/"
tok=open(root+f"benchmarks/mirror7/{t}.in").read().split()
n=int(tok[0]); L0=int(tok[1]); B=int(tok[2]); p=3
A=np.array(tok[p:p+4*n],dtype=float).reshape(n,4); p+=4*n
S=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); p+=n*n
R=np.array(tok[p:p+n*n],dtype=float).reshape(n,n); p+=n*n
m=int(tok[p]); p+=1+2*m
W=np.array(tok[p:p+2*n],dtype=int).reshape(n,2)
ratio=A[:,1]/A[:,2]; rk=np.argsort(np.argsort(ratio))
for f in sys.argv[2:]:
    o=np.array(open(f).read().split(),dtype=int)-1
    s=S[o[:-1],o[1:]]; r=R[o[:-1],o[1:]]
    disp=np.abs(rk[o]-np.arange(n))
    # windows binding?
    atl=(np.arange(n)==W[o,0]-1).sum(); atr=(np.arange(n)==W[o,1]-1).sum()
    print(f.split('/')[-2], "G",s.sum().round(1),"bad(<40)",(s<40).sum(),"S>=90",(s>=90).sum(),"meanS %.1f"%s.mean(),"E %.1f"%r.sum(),"disp mean %.1f max %d"%(disp.mean(),disp.max()),"atL",atl,"atR",atr)
