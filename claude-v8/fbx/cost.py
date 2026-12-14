# cost.py INSTANCE ORDER ADUMP : crude per-link cost (in A) vs realised regret increments along the trajectory
import sys, numpy as np, struct
from tr import load, replay
n,B,Q,o,p,S,R,sm=load(sys.argv[1]); inv=np.argsort(sm)
ordr=[int(v)-1 for v in open(sys.argv[2]).read().split()]; rk=[int(inv[a]) for a in ordr]
raw=open(sys.argv[3],'rb').read(); nn,D=struct.unpack('ii',raw[:8]); alpha=struct.unpack('d',raw[8:16])[0]
A=np.frombuffer(raw[16:],dtype=np.float32).reshape(n,n).astype(float)/alpha
W=(alpha*S-.002*R)/alpha
recs=replay(n,B,o,p,W*alpha,rk)
cr=[];dr=[];ops=[];ages=[]
for r in recs:
    k=(r['pr']>=0)+(r['su']>=0)
    if not k: continue
    x=r['x']; c=0
    if r['pr']>=0: c+=W[r['pr'],x]-A[r['pr'],x]
    if r['su']>=0: c+=W[x,r['su']]-A[x,r['su']]
    cr.append(c); dr.append(r['dreg']/alpha); ops.append(r['op']); ages.append(max(x-r['pr'] if r['pr']>=0 else 0, x-r['su'] if r['su']>=0 else 0))
cr=np.array(cr);dr=np.array(dr);ops=np.array(ops);ages=np.array(ages)
print("ops with links",len(cr),"sum crude %.0f sum dreg %.0f (S-units)  corr %.3f"%(cr.sum(),dr.sum(),np.corrcoef(cr,dr)[0,1]))
for k,nm in ((1,'append'),(2,'prepend'),(3,'join')):
    m=ops==k; print("  %-7s n %3d crude mean %.2f sd %.2f | dreg mean %.2f sd %.2f | corr %.2f | sd(dreg-crude) %.2f"%(nm,m.sum(),cr[m].mean(),cr[m].std(),dr[m].mean(),dr[m].std(),np.corrcoef(cr[m],dr[m])[0,1],(dr[m]-cr[m]).std()))
for lo,hi in ((0,10),(10,25),(25,50),(50,999)):
    m=(ages>=lo)&(ages<hi); print("  maxage %3d-%3d n %3d crude %.2f dreg %.2f"%(lo,hi,m.sum(),cr[m].mean(),dr[m].mean()))
# negative increments?
print("  dreg<0:",(dr<-1e-9).sum(),"min %.2f max %.2f"%(dr.min(),dr.max()))
