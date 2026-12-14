import sys
def load(f):
    t=open(f).read().split(); i=0
    n=int(t[0]);L0=float(t[1]);B=float(t[2]);i=3
    Q=[];O=[];pi=[];po=[]
    for k in range(n): Q.append(float(t[i]));O.append(float(t[i+1]));pi.append(float(t[i+2]));po.append(float(t[i+3]));i+=4
    S=[[float(t[i+a*n+b]) for b in range(n)] for a in range(n)];i+=n*n
    R=[[float(t[i+a*n+b]) for b in range(n)] for a in range(n)];i+=n*n
    m=int(t[i]);i+=1+2*m
    W=[(int(t[i+2*k]),int(t[i+2*k+1])) for k in range(n)]
    return n,L0,B,Q,O,pi,po,S,R,m,W
inst,out=sys.argv[1],sys.argv[2]
n,L0,B,Q,O,pi,po,S,R,m,W=load(inst)
p=[int(x)-1 for x in open(out).read().split()]
q=sum(Q);G=sum(S[p[k-1]][p[k]] for k in range(1,n));rho=.002*(q+G)
sm=sorted(range(n),key=lambda a:O[a]/pi[a] if pi[a]>0 else 1e18);rk={a:i for i,a in enumerate(sm)}
b=[0]*6
for k in range(1,n):
    s=S[p[k-1]][p[k]]; b[min(5,int(s//20))]+=1
print('links by S bucket [0-20,20-40,40-60,60-80,80-100,100]:',b)
d=[abs(rk[p[k]]-k) for k in range(n)]
print('displacement from Smith rank: mean %.1f  max %d  >50: %d  >100: %d'%(sum(d)/n,max(d),sum(x>50 for x in d),sum(x>100 for x in d)))
nwin=sum(1 for l,r in W if not(l==1 and r==n)); print('windowed agents',nwin,'edges',m)
strong=[sum(1 for b2 in range(n) if S[a][b2]>=50) for a in range(n)]
print('strong (>=50) out-degree mean %.1f'%(sum(strong)/n))
# how often best-W successor among strong is used
