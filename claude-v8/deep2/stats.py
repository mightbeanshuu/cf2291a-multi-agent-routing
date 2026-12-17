import sys,math
def rd(fn):
    t=open(fn).read().split(); it=iter(t); nx=lambda: float(next(it))
    n=int(nx()); L=nx(); B=nx(); ag=[]
    for i in range(n): ag.append((nx(),nx(),nx(),nx()))
    S=[[nx() for _ in range(n)] for _ in range(n)]; R=[[nx() for _ in range(n)] for _ in range(n)]
    m=int(nx()); E=[(int(nx()),int(nx())) for _ in range(m)]
    W=[(int(nx()),int(nx())) for _ in range(n)]
    return n,L,B,ag,S,R,E,W
for fn in sys.argv[1:]:
    n,L,B,ag,S,R,E,W=rd(fn)
    xs=[S[a][b] for a in range(n) for b in range(n) if a!=b]
    nz=[x for x in xs if x>0]
    import collections
    print(fn, 'n',n,'nz frac %.4f'%(len(nz)/len(xs)), 'nz per row %.2f'%(len(nz)/n), 'mean nz %.1f'%(sum(nz)/max(1,len(nz))))
    # hist of S
    h=collections.Counter(int(x//10) for x in xs); print(' S deciles', sorted(h.items()))
    # R stats
    rs=[R[a][b] for a in range(n) for b in range(n) if a!=b]; print(' R mean %.3f'%(sum(rs)/len(rs)))
    # rows: count of S>=50
    hi=[sum(1 for b in range(n) if b!=a and S[a][b]>=50) for a in range(n)]
    print(' S>=50 per row mean %.2f min %d max %d'%(sum(hi)/n,min(hi),max(hi)))
    # smith cost
    Q=sum(a[0] for a in ag)
    order=sorted(range(n),key=lambda i: ag[i][1]/ag[i][2])
    T=L;c=0
    for i in order: c+=ag[i][2]*T+ag[i][3]*ag[i][1]; T+=ag[i][1]
    fixed=sum(a[3]*a[1] for a in ag)+L*sum(a[2] for a in ag)
    print(' Q %.0f smithcost/B %.3f fixed/B %.3f'%(Q,c/B,fixed/B), 'win avg %.1f'%(sum(r-l+1 for l,r in W)/n))
