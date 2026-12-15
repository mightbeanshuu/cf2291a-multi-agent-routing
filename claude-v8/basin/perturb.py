import sys, random
# perturb.py IN OUT kind param seed ; kinds: B (scale budget), R (scale risk), S (add uniform noise +-param to S)
fin,fout,kind,par,seed=sys.argv[1],sys.argv[2],sys.argv[3],float(sys.argv[4]),int(sys.argv[5])
random.seed(seed)
t=open(fin).read().split()
n=int(t[0]); out=list(t)
if kind=='B': out[2]=str(int(int(t[2])*par))
p0=3+4*n
if kind=='S':
    for i in range(n*n):
        v=float(t[p0+i])+random.uniform(-par,par); v=min(100,max(0,v)); out[p0+i]="%.3f"%v
if kind=='R':
    for i in range(n*n):
        v=min(1.0,float(t[p0+n*n+i])*par); out[p0+n*n+i]="%.3f"%v
open(fout,'w').write(" ".join(out)+"\n")
