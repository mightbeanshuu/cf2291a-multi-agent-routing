# est.py INST DEPTHFRAC order... : for each order, leftover set at depth d: lookahead-style estimates vs realised tail value. (S-units per leftover link)
import sys, os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from lib import *
I=Inst(sys.argv[1]); n=I.n; frac=float(sys.argv[2]); d=int(frac*n)
Gest=.92*100*(n-1); lam=0.002*(I.Q+Gest); W=I.S-lam*I.R; np.fill_diagonal(W,-1e9)
rk=I.rk; HB=int(sys.argv[3]) if len(sys.argv)>3 and sys.argv[3].isdigit() else 128
files=[f for f in sys.argv[3:] if not f.isdigit()]
band=np.abs(rk[:,None]-rk[None,:])<=HB
Wb=np.where(band,W,-1e9)
HK=int(os.environ.get("HK","12"))
# static top-HK lists (agent ids) in band
inC=np.argsort(-Wb,axis=0)[:HK,:].T   # inC[x] = best predecessors of x
outC=np.argsort(-Wb,axis=1)[:,:HK]    # outC[x] = best successors of x
def hung(C):  # min-cost assignment, square
    m=C.shape[0]; u=np.zeros(m+1); v=np.zeros(m+1); p=np.zeros(m+1,int); way=np.zeros(m+1,int)
    for i in range(1,m+1):
        p[0]=i; j0=0; minv=np.full(m+1,1e18); used=np.zeros(m+1,bool)
        while True:
            used[j0]=True; i0=p[j0]
            cur=C[i0-1]-u[i0]-v[1:]
            upd=(~used[1:])&(cur<minv[1:]); minv[1:][upd]=cur[upd]; way[1:][upd]=j0
            cand=np.where(used[1:],1e18,minv[1:]); j1=int(np.argmin(cand))+1; delta=cand[j1-1]
            u[p[used]]+=delta; v[used]-=delta; minv[~used]-=delta
            j0=j1
            if p[j0]==0: break
        while True:
            j1=way[j0]; p[j0]=p[j1]; j0=j1
            if j0==0: break
    return -v[0] if False else sum(C[p[j]-1,j-1] for j in range(1,m+1))
rows=[]
for f in files:
    p=np.array(rd(f)); U=p[d:]; last=p[d-1]; un=np.zeros(n,bool); un[U]=True
    w=W[p[:-1],p[1:]]; real=w[d-1:].mean()      # realised tail links (incl. link from last)
    # regret in tail
    placed=~un; sm=np.array(I.sm); reg=0.0
    for v in U:
        low=sm[:rk[v]]; q=low[~placed[low]]; reg+=(I.o[v]*I.pin[q]-I.pin[v]*I.o[q]).sum(); placed[v]=True
    regS=reg/I.B*(I.Q+Gest)/len(U)
    # E1: independent best available in/out among top-HK lists (fallback: HKth value - (v1-vHK)/HK)
    def side(C,vals):
        tot=0; nfall=0; kav=[]
        for x in U:
            c=C[x]; a=un[c]; kav.append(a.sum())
            if a.any(): tot+=vals(x,c[np.argmax(a)])
            else: v1=vals(x,c[0]); vk=vals(x,c[-1]); tot+=vk-(v1-vk)/HK; nfall+=1
        return tot/len(U),nfall,np.array(kav)
    ein,fi,kin=side(inC,lambda x,y:W[y,x]); eout,fo,kout=side(outC,lambda x,y:W[x,y])
    E1=.5*(ein+eout)
    # E3: assignment on leftover (+last as extra source), full band matrix
    idx=np.concatenate([[last],U]); m=len(idx); C=-Wb[np.ix_(idx,idx)]; C[:,0]=0.0  # column 0 (into 'last') = free dummy sink for the path end
    C=np.minimum(C,60.0)   # cap: a missing link costs at most +60 (value -60)
    ap=-hung(C)/len(U)
    # E4: number of leftover agents with <=2 available top-HK partners
    rows.append((I.stats(p)['pts'],real,regS,E1,ap,(kin<=2).mean(),(kout<=2).mean(),kin.mean(),fi+fo, w[:d-1].mean()))
r=np.array(rows)
names=['pts','real tail W/link','tail regret/link','E1 indep. best (H-like)','E3 assignment','share kin<=2','share kout<=2','mean avail in-cands','fallbacks','prefix W/link']
print('%s depth %d (%d left), %d orders, band %d'%(sys.argv[1].split('/')[-1],d,n-d,len(rows),HB))
for i,nm in enumerate(names): print('  %-26s mean %8.3f sd %7.3f   corr with realised tail W/link %+.2f   corr with final pts %+.2f'%(nm,r[:,i].mean(),r[:,i].std(),np.corrcoef(r[:,i],r[:,1])[0,1] if r[:,i].std()>0 else 0,np.corrcoef(r[:,i],r[:,0])[0,1] if r[:,i].std()>0 else 0))
if '-v' in os.environ.get('EST',''):
    for row in rows: print(' '.join('%.2f'%x for x in row))
