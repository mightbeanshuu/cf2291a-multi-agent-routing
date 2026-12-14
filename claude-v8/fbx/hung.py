import numpy as np
def lsa(C):
    """min-cost assignment, rows<=cols (e-maxx Hungarian, numpy inner loop). returns (rows, cols)"""
    C=np.asarray(C,float); n,m=C.shape; assert n<=m
    u=np.zeros(n+1); v=np.zeros(m+1); p=np.zeros(m+1,int); way=np.zeros(m+1,int)
    for i in range(1,n+1):
        p[0]=i; j0=0; minv=np.full(m+1,np.inf); used=np.zeros(m+1,bool)
        while True:
            used[j0]=True; i0=p[j0]
            cur=C[i0-1]-u[i0]-v[1:]
            free=~used[1:]
            upd=free&(cur<minv[1:]); minv[1:][upd]=cur[upd]; way[1:][upd]=j0
            cand=np.where(free,minv[1:],np.inf); j1=int(np.argmin(cand))+1; delta=cand[j1-1]
            u[p[used]]+=delta; v[used]-=delta; minv[~used]-=delta
            j0=j1
            if p[j0]==0: break
        while True:
            j1=way[j0]; p[j0]=p[j1]; j0=j1
            if j0==0: break
    cols=np.zeros(n,int)
    for j in range(1,m+1):
        if p[j]: cols[p[j]-1]=j-1
    return np.arange(n),cols
if __name__=="__main__":
    import itertools
    rng=np.random.default_rng(1)
    for _ in range(50):
        n=int(rng.integers(1,6)); m=int(rng.integers(n,7)); C=rng.random((n,m))
        r,c=lsa(C); best=min(sum(C[i,pm[i]] for i in range(n)) for pm in itertools.permutations(range(m),n))
        assert abs(C[r,c].sum()-best)<1e-9
    print("ok")
