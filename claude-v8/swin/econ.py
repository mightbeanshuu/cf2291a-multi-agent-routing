# econ.py: ChatGPT idea 1 diagnostic. For each champion order, inversion penalty d = (O_i*pin_j - O_j*pin_i)/B
# for pairs placed i before j where Smith says j first (d>0). For tau, count violated artificial precedences and the
# mean/max number of 'available' agents along the champion prefix (all real preds and artificial preds placed).
import sys
import numpy as np
def load(f):
    t=open(f).read().split(); n=int(t[0]); B=float(t[2]); a=np.array(t[3:3+4*n],float).reshape(n,4)
    p=3+4*n+2*n*n; m=int(t[p]); e=np.array(t[p+1:p+1+2*m],int).reshape(m,2)-1 if m else np.zeros((0,2),int)
    w=np.array(t[p+1+2*m:p+1+2*m+2*n],int).reshape(n,2)
    return n,B,a[:,1],a[:,2],e,w
tests=sys.argv[1:]
taus=[1e-6,3e-6,1e-5,3e-5,1e-4,3e-4,1e-3]
for tt in tests:
    n,B,O,P,E,W=load(f'benchmarks/mirror7/{tt}.in')
    perm=np.array(open(f'claude-v8/swin/base/{tt}.out').read().split(),int)-1
    pos=np.empty(n,int); pos[perm]=np.arange(n)
    # D[i][j] = cost increase if i before j instead of j before i  = (O_i P_j - O_j P_i)/B ; positive -> j should go first
    D=(np.outer(O,P)-np.outer(P,O))/B
    before=pos[:,None]<pos[None,:]
    inv=D[before & (D>0)]
    line=[f"{tt} n{n} inversions {len(inv)} median_d {np.median(inv) if len(inv) else 0:.2e} max_d {inv.max() if len(inv) else 0:.2e} |"]
    realpred=[[] for _ in range(n)]
    for u,v in E: realpred[v].append(u)
    for tau in taus:
        viol=int((inv>tau).sum())
        # artificial precedence j -> i when D[i][j] > tau (i before j costs > tau)  i.e. j must precede i
        A=(D>tau)   # A[i][j]: i before j is expensive -> j must come before i
        req=[set(np.nonzero(A[i])[0].tolist())|set(realpred[i]) for i in range(n)]
        placed=np.zeros(n,bool); avail=[]
        cnt_need=np.array([len(r) for r in req])
        # count available along champion prefix (ignoring violations: count agents with all required placed)
        needleft=cnt_need.copy(); revreq=[[] for _ in range(n)]
        for i in range(n):
            for j in req[i]: revreq[j].append(i)
        for k in range(n):
            avail.append(int(((needleft==0)&(~placed)).sum()))
            x=perm[k]; placed[x]=True
            for i in revreq[x]: needleft[i]-=1
        line.append(f"tau{tau:.0e}: viol {viol} avail mean {np.mean(avail):.1f} max {max(avail)}")
    print(" ".join(line[:1])); [print("   ",l) for l in line[1:]]
