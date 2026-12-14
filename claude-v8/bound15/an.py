import sys,math
def rd(p):
    t=open(p).read().split();it=iter(t);n=int(next(it));L=int(next(it));B=int(next(it))
    A=[(float(next(it)),int(next(it)),int(next(it)),int(next(it))) for _ in range(n)]
    S=[[float(next(it)) for _ in range(n)] for _ in range(n)]
    R=[[float(next(it)) for _ in range(n)] for _ in range(n)]
    m=int(next(it));E=[(int(next(it))-1,int(next(it))-1) for _ in range(m)]
    W=[(int(next(it)),int(next(it))) for _ in range(n)]
    return n,L,B,A,S,R,E,W
def cost(order,L,A):
    c=0;ctx=L
    for a in order: c+=A[a][2]*ctx+A[a][3]*A[a][1]; ctx+=A[a][1]
    return c
n,L,B,A,S,R,E,W=rd(sys.argv[1]);o=[int(x)-1 for x in open(sys.argv[2]).read().split()]
Q=sum(a[0] for a in A);G=sum(S[o[k]][o[k+1]] for k in range(n-1));Rk=sum(R[o[k]][o[k+1]] for k in range(n-1))
C=cost(o,L,A)
sm=sorted(range(n),key=lambda i:A[i][1]/A[i][2])
Cs=cost(sm,L,A)
U=Q+100*(n-1)
print("n %d m %d Q %.0f avgS %.2f C/B %.4f Csmith/B %.4f regret/B %.4f risk %.1f pts %.4f"%(n,len(E),Q,G/(n-1),C/B,Cs/B,(C-Cs)/B,Rk,100*(Q+G)/U*math.exp(-C/B-0.002*Rk)))
# rank displacement
rk={a:i for i,a in enumerate(sm)}
d=[abs(rk[o[k]]-k) for k in range(n)];print("rank disp mean %.1f max %d"%(sum(d)/n,max(d)))
# best-successor stats: avg max S per row
print("avg rowmax S %.2f"%(sum(max(S[i][j] for j in range(n) if j!=i) for i in range(n))/n))
win=sum(1 for w in W if w[1]-w[0]<n-1);print("windowed agents",win)
