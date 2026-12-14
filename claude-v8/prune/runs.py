import sys
import numpy as np
fn=sys.argv[1];t=open(fn).read().split();n=int(t[0]);L=int(t[1]);B=int(t[2]);p=3
o=[];pin=[];pout=[];q=[]
for i in range(n):q.append(float(t[p]));o.append(int(t[p+1]));pin.append(int(t[p+2]));pout.append(int(t[p+3]));p+=4
S=np.array(t[p:p+n*n],dtype=float).reshape(n,n);p+=n*n;R=np.array(t[p:p+n*n],dtype=float).reshape(n,n)
sm=sorted(range(n),key=lambda a:o[a]/max(pin[a],1e-9));rk={a:i for i,a in enumerate(sm)}
for of in sys.argv[2:]:
    od=[int(x)-1 for x in open(of).read().split()]
    s=[S[od[i],od[i+1]] for i in range(n-1)];r=[R[od[i],od[i+1]] for i in range(n-1)]
    weak=[x<50 for x in s]
    # regret: cost - smith cost
    def cost(order):
        tok=L;c=0
        for u in order:c+=pin[u]*tok+pout[u]*o[u];tok+=o[u]
        return c
    reg=(cost(od)-cost(sm))/B
    disp=np.mean([abs(rk[u]-k) for k,u in enumerate(od)])
    cum=np.cumsum(weak)
    print(f"{of:28s} G={sum(s):8.0f} meanS={np.mean(s):6.2f} weak={sum(weak):3d} sumR={sum(r):6.2f} regret/B={reg:.4f} meanDisp={disp:5.1f} weak@.25/.5/.75n={cum[n//4]},{cum[n//2]},{cum[3*n//4]}")
