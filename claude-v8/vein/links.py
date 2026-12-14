import sys
def load(inst):
    t=open(inst).read().split();i=0
    n=int(t[0]);L0=int(t[1]);B=int(t[2]);i=3;Q=0;o=[];pin=[];pout=[]
    for _ in range(n):Q+=float(t[i]);o.append(int(t[i+1]));pin.append(int(t[i+2]));pout.append(int(t[i+3]));i+=4
    S=[[float(t[i+a*n+b]) for b in range(n)] for a in range(n)];i+=n*n
    R=[[float(t[i+a*n+b]) for b in range(n)] for a in range(n)];i+=n*n
    m=int(t[i]);i+=1;E=[]
    for _ in range(m):E.append((int(t[i])-1,int(t[i+1])-1));i+=2
    W=[]
    for _ in range(n):W.append((int(t[i])-1,int(t[i+1])-1));i+=2
    return n,L0,B,Q,o,pin,pout,S,R,E,W
inst,ordf=sys.argv[1],sys.argv[2]
n,L0,B,Q,o,pin,pout,S,R,E,W=load(inst)
p=[int(x)-1 for x in open(ordf).read().split()]
import statistics as st
allS=[S[a][b] for a in range(n) for b in range(n) if a!=b]
allS.sort()
def q(x):return allS[int(x*(len(allS)-1))]
print(f"n {n} edges {len(E)} S quantiles .5 {q(.5):.1f} .8 {q(.8):.1f} .9 {q(.9):.1f} .95 {q(.95):.1f} .99 {q(.99):.1f}")
lk=[S[p[k]][p[k+1]] for k in range(n-1)];lr=[R[p[k]][p[k+1]] for k in range(n-1)]
for th in (50,70,80,90):print(f"  links with S<{th}: {sum(x<th for x in lk)}  (share of all pairs with S>={th}: {sum(x>=th for x in allS)/len(allS):.3f})")
print(f"  mean S/link {sum(lk)/(n-1):.1f}  mean R/link {sum(lr)/(n-1):.3f}")
# per-row strong out-degree
for th in (80,90):
    deg=[sum(S[a][b]>=th for b in range(n) if b!=a) for a in range(n)]
    print(f"  out-degree S>={th}: min {min(deg)} median {sorted(deg)[n//2]} max {max(deg)}; zero-degree agents {sum(d==0 for d in deg)}")
