# cal.py INSTANCE ORDER DUMP : how well do the h tables predict realised end values along a given order's frontier trajectory
import sys, numpy as np, struct
from tr import load, replay
n,B,Q,o,p,S,R,sm=load(sys.argv[1]); inv=np.argsort(sm)
ordr=[int(v)-1 for v in open(sys.argv[2]).read().split()]; rk=[int(inv[a]) for a in ordr]
G=sum(S[rk[k],rk[k+1]] for k in range(n-1)); alpha=1/(Q+G); W=alpha*S-.002*R
recs=replay(n,B,o,p,W,rk)
raw=open(sys.argv[3],'rb').read(); nn,D=struct.unpack('ii',raw[:8]); tab=np.frombuffer(raw[8:],dtype=np.float32).reshape(2,n,D+1)/alpha
rows=[] # (side, u, x_close, d_at_sample, h, r, w, dreg_share)
for r in recs:
    k=(r['pr']>=0)+(r['su']>=0)
    if not k: continue
    x=r['x']
    for side,u in ((0,r['pr']),(1,r['su'])):
        if u<0: continue
        wl=(W[u,x] if side==0 else W[x,u])/alpha; dr=r['dreg']/k/alpha
        for lev in range(u,x):
            d=min(lev-u,D); rows.append((side,u,x,lev-u,tab[side,u,d],wl-dr,wl,dr,x-u))
A=np.array(rows)
h=A[:,4]; rr=A[:,5]; age=A[:,3]
def fit(X,y):
    X=np.column_stack([np.ones(len(y))]+X); b,res,_,_=np.linalg.lstsq(X,y,rcond=None); e=y-X@b; return b,e.std()
print("samples",len(A),"ends",len(set((a[0],a[1]) for a in rows)),"mean r %.1f sd %.1f mean h %.1f sd %.1f corr %.3f"%(rr.mean(),rr.std(),h.mean(),h.std(),np.corrcoef(h,rr)[0,1]))
b,e=fit([h],rr); print(" r ~ h: b",np.round(b,3),"resid sd %.2f"%e)
b,e=fit([h,age],rr); print(" r ~ h+age: b",np.round(b,3),"resid sd %.2f"%e)
b,e=fit([h],A[:,6]); print(" w ~ h: b",np.round(b,3),"resid sd %.2f"%e)
# at birth only
m=age==0; b,e=fit([h[m]],rr[m]); print(" birth only: n",m.sum(),"b",np.round(b,3),"resid sd %.2f corr %.3f"%(e,np.corrcoef(h[m],rr[m])[0,1]), "mean h-r %.1f"%(h[m]-rr[m]).mean())
for lo,hi in ((0,5),(5,15),(15,30),(30,60),(60,999)):
    m=(age>=lo)&(age<hi)
    if m.sum()>10: print("  age %d-%d n %d mean h %.1f mean r %.1f mean(h-r) %.1f sd(h-r) %.1f corr %.2f"%(lo,hi,m.sum(),h[m].mean(),rr[m].mean(),(h[m]-rr[m]).mean(),(h[m]-rr[m]).std(),np.corrcoef(h[m],rr[m])[0,1]))
# remaining life: time-to-close
ttc=A[:,8]-A[:,3]
for lo,hi in ((1,3),(3,8),(8,20),(20,50),(50,999)):
    m=(ttc>=lo)&(ttc<hi)
    if m.sum()>10: print("  time-to-close %d-%d n %d mean(h-r) %.1f sd(h-r) %.1f"%(lo,hi,m.sum(),(h[m]-rr[m]).mean(),(h[m]-rr[m]).std()))
