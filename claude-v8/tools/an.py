import sys,math
for t in range(1,26):
    f=f"/Users/mac/Desktop/codeforces-2291A-multi-agent-routing/benchmarks/mirror7/t{t:02d}.in"
    tok=open(f).read().split();p=0
    def nx():
        global p; p+=1; return tok[p-1]
    n=int(nx());L0=int(nx());B=int(nx())
    A=[(float(nx()),int(nx()),int(nx()),int(nx())) for i in range(n)]
    S=[[float(nx()) for j in range(n)] for i in range(n)]
    R=[[float(nx()) for j in range(n)] for i in range(n)]
    m=int(nx()); E=[(int(nx()),int(nx())) for i in range(m)]
    W=[(int(nx()),int(nx())) for i in range(n)]
    Q=sum(a[0] for a in A)
    fixedc=sum(a[3]*a[1] for a in A)+L0*sum(a[2] for a in A)
    # smith order cost
    o=sorted(range(n),key=lambda i:A[i][1]/A[i][2])
    def cost(o):
        c=0;ctx=L0
        for i in o: c+=A[i][2]*ctx+A[i][3]*A[i][1]; ctx+=A[i][1]
        return c
    cs=cost(o); cw=cost(o[::-1])
    ww=sum(r-l+1 for l,r in W)/n
    tight=sum(1 for l,r in W if r-l+1<n)
    smax=sum(max(S[i][j] for j in range(n) if j!=i) for i in range(n))
    savg=sum(map(sum,S))/(n*n)
    print(f"t{t:02d} n={n} m={m} Q={Q:.0f} fixed/B={fixedc/B:.3f} smith/B={cs/B:.3f} worst/B={cw/B:.3f} winAvg={ww:.0f} nTightWin={tight} Savg={savg:.1f} rowmaxS sum={smax:.0f} logterm-scale dS 1/(Q+G)~{1/(Q+smax):.2e}")
