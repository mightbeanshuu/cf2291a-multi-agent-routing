# crop.py SRC OUT n seed : take n random agents (agents + S/R submatrix), B scaled by Smith-cost ratio, no edges/windows (genref adds them)
import sys,numpy as np
src,out,k,seed=sys.argv[1],sys.argv[2],int(sys.argv[3]),int(sys.argv[4])
t=open(src).read().split();n=int(t[0]);L=int(t[1]);B=int(t[2]);rng=np.random.default_rng(seed)
ag=np.array(t[3:3+4*n],float).reshape(n,4);S=np.array(t[3+4*n:3+4*n+n*n],float).reshape(n,n);R=np.array(t[3+4*n+n*n:3+4*n+2*n*n],float).reshape(n,n)
def cs(a):
    o=a[:,1];p=a[:,2];po=a[:,3];s=np.argsort(o/p,kind='stable');T=L+np.concatenate(([0],np.cumsum(o[s])[:-1]));return (p[s]*T).sum()+(po*o).sum()
sel=rng.choice(n,k,replace=False);a=ag[sel];Bn=int(B/cs(ag)*cs(a))
with open(out,'w') as f:
    f.write(f"{k} {L} {Bn}\n")
    for r in a: f.write(' '.join(t[3+4*i+j] for i in [0] for j in range(0))+'%s %d %d %d\n'%(('%.3f'%r[0]),r[1],r[2],r[3]))
    for M in(S,R):
        for i in sel: f.write(' '.join('%.3f'%M[i][j] for j in sel)+'\n')
    f.write('0\n'+' '.join(f'1 {k}' for _ in range(k))+'\n')
