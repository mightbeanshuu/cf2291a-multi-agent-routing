import sys,math
def rd(fn):
    t=open(fn).read().split(); it=iter(t); nx=lambda: float(next(it))
    n=int(nx()); L=nx(); B=nx(); Q=0
    for i in range(n): Q+=nx(); nx(); nx(); nx()
    S=[[nx() for _ in range(n)] for _ in range(n)]; R=[[nx() for _ in range(n)] for _ in range(n)]
    m=int(nx()); 
    for _ in range(m): nx(); nx()
    W=[(nx(),nx()) for _ in range(n)]
    return n,Q,S,R,m,W
for fn in sys.argv[1:]:
    n,Q,S,R,m,W=rd(fn)
    def corr(xs,ys):
        k=len(xs); mx=sum(xs)/k; my=sum(ys)/k
        cxy=sum((a-mx)*(b-my) for a,b in zip(xs,ys))/k; vx=sum((a-mx)**2 for a in xs)/k; vy=sum((b-my)**2 for b in ys)/k
        return cxy/math.sqrt(vx*vy) if vx>1e-12 and vy>1e-12 else 0
    xs=[S[a][b] for a in range(n) for b in range(n) if a!=b]; ys=[S[b][a] for a in range(n) for b in range(n) if a!=b]
    rs=[R[a][b] for a in range(n) for b in range(n) if a!=b]
    sym=corr(xs,ys); sr=corr(xs,rs)
    sm=sum(xs); mx=sum(max(S[a][b] for b in range(n) if b!=a) for a in range(n))
    sparse= sm/(n*(n-1)) < .3*mx/n
    hi=sum(1 for x in xs if x>=50); path= hi<.05*n*(n-1) and Q>10*n
    if sym>.3 and not sparse: path=True
    wf=sum(r-l+1 for l,r in W)/n/n
    fam='hbLS(clustered)' if (n>40 and sym>.3) else ('sparse-iid' if sparse and not path else ('pathFam' if path else ('corr' if sr>.5 else 'ordinary')))
    print(fn.split('/')[-1], n, 'm=%d'%m, 'Q/n=%.1f'%(Q/n), 'sym=%.2f'%sym, 'corrSR=%.2f'%sr, 'sparse=%d'%sparse, 'path=%d'%path, 'winfrac=%.2f'%wf, '->', fam)
