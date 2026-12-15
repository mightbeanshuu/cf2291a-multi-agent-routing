import sys
def rd(fn):
    t=open(fn).read().split(); it=iter(t); nx=lambda: float(next(it))
    n=int(nx()); L=nx(); B=nx(); Q=0; o=[];pi=[];po=[]
    for i in range(n): Q+=nx(); o.append(nx()); pi.append(nx()); po.append(nx())
    S=[[nx() for _ in range(n)] for _ in range(n)]; R=[[nx() for _ in range(n)] for _ in range(n)]
    return n,L,B,Q,o,pi,po,S,R
for a in sys.argv[1:]:
    inst,out=a.split(':')
    n,L,B,Q,o,pi,po,S,R=rd(inst); p=[int(x)-1 for x in open(out).read().split()]
    tok=L;c=0
    for u in p: c+=pi[u]*tok+po[u]*o[u]; tok+=o[u]
    G=sum(S[p[k]][p[k+1]] for k in range(n-1)); E=sum(R[p[k]][p[k+1]] for k in range(n-1))
    print(out.split('/')[-1], 'G/link %.1f R/link %.3f cost/B %.3f'%(G/(n-1),E/(n-1),c/B))
