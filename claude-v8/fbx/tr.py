# tr.py INSTANCE ORDER : replay an order through the frontier process (Smith-rank levels), report op mix, end ages, realised values, regret increments
import sys, numpy as np
from functools import cmp_to_key
def load(fn):
    t=open(fn).read().split(); n=int(t[0]); L0=float(t[1]); B=float(t[2])
    A=np.array(t[3:3+4*n],float).reshape(n,4); o=A[:,1]; pin=A[:,2]; Q=A[:,0].sum()
    S=np.array(t[3+4*n:3+4*n+n*n],float).reshape(n,n); R=np.array(t[3+4*n+n*n:3+4*n+2*n*n],float).reshape(n,n)
    sm=sorted(range(n),key=cmp_to_key(lambda a,b:-1 if o[a]*pin[b]<o[b]*pin[a] else (1 if o[a]*pin[b]>o[b]*pin[a] else 0)))
    sm=np.array(sm); return n,B,Q,o[sm],pin[sm],S[np.ix_(sm,sm)],R[np.ix_(sm,sm)],sm
def replay(n,B,o,p,W,rk):
    # rk: order as ranks. returns per-level records
    pos=[0]*n
    for k,a in enumerate(rk): pos[a]=k
    nxt=[-1]*n; prv=[-1]*n
    for k in range(n-1): nxt[rk[k]]=rk[k+1]; prv[rk[k+1]]=rk[k]
    # fragments at level x: maximal runs of positions whose ranks <=x
    recs=[]; prevreg=0.0; smith=0.0; T=0.0
    for x in range(n):
        smith+=p[x]*T; T+=o[x]
        frs=[]; k=0
        while k<n:
            if rk[k]<=x:
                j=k
                while j+1<n and rk[j+1]<=x: j+=1
                mem=rk[k:j+1]; O=sum(o[a] for a in mem); P=sum(p[a] for a in mem)
                ic=0.0; t=0.0
                for a in mem: ic+=p[a]*t; t+=o[a]
                frs.append((O/P,O,P,ic,mem[0],mem[-1],len(mem))); k=j+1
            else: k+=1
        frs.sort(); cr=0.0; so=0.0; ic=0.0
        for f in frs: cr+=so*f[2]; so+=f[1]; ic+=f[3]
        reg=(ic+cr-smith)/B
        pr=prv[x] if prv[x]>=0 and prv[x]<x else -1; su=nxt[x] if nxt[x]>=0 and nxt[x]<x else -1
        op=(1 if pr>=0 else 0)+(2 if su>=0 else 0)
        w=(W[pr,x] if pr>=0 else 0)+(W[x,su] if su>=0 else 0)
        recs.append(dict(x=x,op=op,pr=pr,su=su,w=w,dreg=reg-prevreg,nf=len(frs),reg=reg,frs=frs)); prevreg=reg
    return recs
if __name__=="__main__":
    n,B,Q,o,p,S,R,sm=load(sys.argv[1]); inv=np.argsort(sm)
    for f in sys.argv[2:]:
        ordr=[int(v)-1 for v in open(f).read().split()]; rk=[int(inv[a]) for a in ordr]
        G=sum(S[rk[k],rk[k+1]] for k in range(n-1)); alpha=1/(Q+G); W=alpha*S-.002*R
        recs=replay(n,B,o,p,W,rk)
        ops=np.bincount([r['op'] for r in recs],minlength=4)
        ages=[r['x']-r['pr'] for r in recs if r['pr']>=0]+[r['x']-r['su'] for r in recs if r['su']>=0]
        val=[]; # realised value per closed end in S units
        for r in recs:
            k=(r['pr']>=0)+(r['su']>=0)
            if k: val+= [ (r['w']-r['dreg'])/k/alpha ]*k
        print(f.split('/')[-1],"n",n,"ops single/append/prepend/join",ops,"nf mean %.1f max %d"%(np.mean([r['nf'] for r in recs]),max(r['nf'] for r in recs)),
              "age mean %.1f med %.0f p90 %.0f"%(np.mean(ages),np.median(ages),np.percentile(ages,90)),
              "regret %.4f"%recs[-1]['reg'],"realised/end S-units mean %.1f sd %.1f"%(np.mean(val),np.std(val)),
              "dreg/link S-units by op a/p/j: %.1f %.1f %.1f"%tuple(np.mean([r['dreg']/alpha for r in recs if r['op']==k]) for k in (1,2,3)),
              "S-unit=1/alpha/B... alpha %.3g"%alpha)
