# genref.py SRC OUT seed sigma mfrac [wf hw dmax] : keep agents, S/R, L, B of SRC; hidden reference order = argsort(Smith rank + N(0,sigma*n));
# windows on a share wf: [pos-x,pos+y], x,y ~ U[0,hw*n]; m = mfrac*n edges u->v with u before v in ref, ref distance U[1,dmax*n]
import sys,numpy as np
a=sys.argv;src,out,seed,sg,mf=a[1],a[2],int(a[3]),float(a[4]),float(a[5])
wf,hw,dm=(float(x) for x in (a[6:9]+['.18','.1','.24'][len(a[6:9]):]))
t=open(src).read().split();n=int(t[0]);rng=np.random.default_rng(seed)
p=3+4*n+2*n*n;body=t[:p]
ag=np.array(t[3:3+4*n],float).reshape(n,4);o=ag[:,1];pin=ag[:,2]
sm=np.argsort(o/pin,kind='stable');rk=np.empty(n,int);rk[sm]=np.arange(n)
ref=np.argsort(rk+rng.normal(0,sg*n,n),kind='stable');pos=np.empty(n,int);pos[ref]=np.arange(n)
l=np.ones(n,int);r=np.full(n,n);w=rng.random(n)<wf;H=max(1,int(hw*n))
l[w]=np.maximum(1,pos[w]+1-rng.integers(0,H+1,w.sum()));r[w]=np.minimum(n,pos[w]+1+rng.integers(0,H+1,w.sum()))
E=set();M=int(mf*n);D=max(2,int(dm*n));g=0
while len(E)<M and g<10**6:
    g+=1;i=int(rng.integers(0,n));j=i+int(rng.integers(1,D+1))
    if j<n:E.add((int(ref[i]),int(ref[j])))
with open(out,'w') as f:
    f.write(' '.join(body[:3])+'\n'+' '.join(body[3:])+'\n'+str(len(E))+'\n')
    for u,v in E:f.write(f"{u+1} {v+1}\n")
    f.write(' '.join(f"{l[i]} {r[i]}" for i in range(n))+'\n')
