import sys,math
def load(f):
    t=open(f).read().split(); n=int(t[0]);L=int(t[1]);B=int(t[2]); i=3
    A=[(float(t[i+4*k]),int(t[i+4*k+1]),int(t[i+4*k+2]),int(t[i+4*k+3])) for k in range(n)]; i+=4*n
    S=[[float(x) for x in t[i+r*n:i+r*n+n]] for r in range(n)]; i+=n*n
    R=[[float(x) for x in t[i+r*n:i+r*n+n]] for r in range(n)]; i+=n*n
    return n,L,B,A,S,R
n,L,B,A,S,R=load(sys.argv[1])
srk={a:k for k,a in enumerate(sorted(range(n),key=lambda a:A[a][1]/A[a][2]))}
for f in sys.argv[2:]:
    o=[int(x)-1 for x in open(f).read().split()]
    ctx=L;C=0;G=0;E=0
    for k,a in enumerate(o):
        C+=A[a][2]*ctx+A[a][3]*A[a][1]; ctx+=A[a][1]
        if k+1<n: G+=S[a][o[k+1]]; E+=R[a][o[k+1]]
    Q=sum(a[0] for a in A); U=Q+100*(n-1)
    disp=sum(abs(srk[a]-k) for k,a in enumerate(o))/n
    print(f"{f}: pts {100*(Q+G)/U*math.exp(-C/B)*math.exp(-.002*E):.4f} logQG {math.log(Q+G):.5f} C/B {C/B:.5f} .002E {.002*E:.5f} G/l {G/(n-1):.2f} E/l {E/(n-1):.4f} meanRankDisp {disp:.1f}")
