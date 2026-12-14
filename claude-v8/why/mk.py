# mk.py mask INST OUT mode(hard|soft) delta minshare order... : union-graph masked instance
#   links present in >= minshare (count) of the given orders are "allowed"; others get S=0,R=1 (hard) or S-=delta (soft)
import sys, numpy as np
def load(path):
    t=open(path).read().split(); n=int(t[0]); return t,n
def write(t,n,S,R,out):
    f=open(out,'w'); f.write(' '.join(t[:3])+'\n')
    for i in range(n): f.write(' '.join(t[3+4*i:7+4*i])+'\n')
    for M in (S,R):
        for i in range(n): f.write(' '.join('%.3f'%x for x in M[i])+'\n')
    rest=t[3+4*n+2*n*n:]; m=int(rest[0]); f.write(rest[0]+'\n')
    for k in range(m): f.write(rest[1+2*k]+' '+rest[2+2*k]+'\n')
    w=rest[1+2*m:]
    for i in range(n): f.write(w[2*i]+' '+w[2*i+1]+'\n')
    f.close()
if sys.argv[1]=='mask':
    inst,out,mode,delta,minc=sys.argv[2],sys.argv[3],sys.argv[4],float(sys.argv[5]),int(sys.argv[6])
    t,n=load(inst)
    S=np.array(t[3+4*n:3+4*n+n*n],float).reshape(n,n); R=np.array(t[3+4*n+n*n:3+4*n+2*n*n],float).reshape(n,n)
    cnt=np.zeros((n,n),int)
    for f in sys.argv[7:]:
        p=[int(x)-1 for x in open(f).read().split()]
        for a,b in zip(p[:-1],p[1:]): cnt[a,b]+=1
    ok=cnt>=minc
    sys.stderr.write("allowed links %d (%.1f per row)\n"%(ok.sum(),ok.sum()/n))
    if mode=='hard': S=np.where(ok,S,0.0); R=np.where(ok,R,1.0)
    else: S=np.where(ok,S,np.maximum(S-delta,0.0))
    write(t,n,S,R,out)
