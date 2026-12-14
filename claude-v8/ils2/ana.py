import sys, numpy as np
inp, outs = sys.argv[1], sys.argv[2:]
t=open(inp).read().split(); n=int(t[0]); L=int(t[1]); B=int(t[2]); i=3
q=[];o=[];pi=[];po=[]
for k in range(n): q.append(float(t[i])); o.append(int(t[i+1])); pi.append(int(t[i+2])); po.append(int(t[i+3])); i+=4
S=np.array(t[i:i+n*n],dtype=float).reshape(n,n); i+=n*n
R=np.array(t[i:i+n*n],dtype=float).reshape(n,n); i+=n*n
rat=[o[k]/pi[k] for k in range(n)]; sm=sorted(range(n),key=lambda k:rat[k]); rk=[0]*n
for r,a in enumerate(sm): rk[a]=r
sols=[]
for f in outs:
    x=[int(v)-1 for v in open(f).read().split()]; sols.append(x)
    d=np.array([p-rk[a] for p,a in enumerate(x)])
    # inversion cost
    C=0;T=L
    for a in x: C+=pi[a]*T+po[a]*o[a]; T+=o[a]
    C0=0;T=L
    for a in sm: C0+=pi[a]*T+po[a]*o[a]; T+=o[a]
    s=[S[x[k],x[k+1]] for k in range(n-1)]; r=[R[x[k],x[k+1]] for k in range(n-1)]
    print(f.split('/')[-2], "absdisp mean %.2f max %d  regret/B %.5f  Smith C/B %.4f  meanS %.2f meanR %.4f  S<80: %d  R>0.3: %d"%(np.abs(d).mean(),np.abs(d).max(),(C-C0)/B,C0/B,np.mean(s),np.mean(r),sum(1 for v in s if v<80),sum(1 for v in r if v>0.3)))
if len(sols)==2:
    e0=set((sols[0][k],sols[0][k+1]) for k in range(n-1)); e1=set((sols[1][k],sols[1][k+1]) for k in range(n-1))
    print("common links",len(e0&e1),"of",n-1)
