# rewire_w.py SRC WITNESS_ORDER OUT seed frac : m=frac*n edges u->v with u before v in the witness order (feasible by construction),
# ~90 % agreeing with Smith, Smith-rank distance U[1,.24n]
import sys,numpy as np,collections
src,wit,out,seed,fr=sys.argv[1],sys.argv[2],sys.argv[3],int(sys.argv[4]),float(sys.argv[5])
t=open(src).read().split();n=int(t[0]);rng=np.random.default_rng(seed)
p=3+4*n+2*n*n;m=int(t[p]);body=t[:p];old=[(int(t[p+1+2*k])-1,int(t[p+2+2*k])-1) for k in range(m)];win=t[p+1+2*m:p+1+2*m+2*n]
ag=np.array(t[3:3+4*n],float).reshape(n,4);o=ag[:,1];pin=ag[:,2]
sm=np.argsort(o/pin,kind='stable');rk=np.empty(n,int);rk[sm]=np.arange(n)
w=[int(x)-1 for x in open(wit).read().split()];pos=np.empty(n,int);pos[w]=np.arange(n)
E=set(old);M=int(fr*n);g=0
while len(E)<M and g<500000:
    g+=1;v=int(rng.integers(n));d=int(rng.integers(1,int(.24*n)))
    ru=rk[v]-d if rng.random()<.9 else rk[v]+d
    if not 0<=ru<n:continue
    u=int(sm[ru])
    if pos[u]<pos[v]:E.add((u,v))
with open(out,'w') as f:
    f.write(' '.join(body[:3])+'\n'+' '.join(body[3:])+'\n'+str(len(E))+'\n')
    for u,v in E:f.write(f"{u+1} {v+1}\n")
    f.write(' '.join(win)+'\n')
