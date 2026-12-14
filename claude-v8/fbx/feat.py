# feat.py INSTANCE ORDER ADUMP : candidate open-end value features vs realised values along an order's frontier trajectory
import sys, numpy as np, struct
from tr import load, replay
from hung import lsa
n,B,Q,o,p,S,R,sm=load(sys.argv[1]); inv=np.argsort(sm)
ordr=[int(v)-1 for v in open(sys.argv[2]).read().split()]; rk=[int(inv[a]) for a in ordr]
raw=open(sys.argv[3],'rb').read(); nn,D=struct.unpack('ii',raw[:8]); alpha=struct.unpack('d',raw[8:16])[0]
A=np.frombuffer(raw[16:],dtype=np.float32).reshape(n,n).astype(float)/alpha; A[A<-1e6]=-1e6
W=alpha*S-.002*R
recs=replay(n,B,o,p,W,rk)
close={} # (side,u)->(x, r, w, dreg)
for r in recs:
    k=(r['pr']>=0)+(r['su']>=0)
    if not k: continue
    x=r['x']
    for side,u in ((0,r['pr']),(1,r['su'])):
        if u>=0: close[(side,u)]=(x,((W[u,x] if side==0 else W[x,u])-r['dreg']/k)/alpha,(W[u,x] if side==0 else W[x,u])/alpha,r['dreg']/k/alpha)
rows=[]
step=int(sys.argv[4]) if len(sys.argv)>4 else 3
for x in range(0,n-5,step):
    tails=[u for (s,u),c in close.items() if s==0 and u<=x<c[0]]; heads=[u for (s,u),c in close.items() if s==1 and u<=x<c[0]]
    F=list(range(x+1,min(n,x+1+D)))
    # ends-only AP: tails x future in-slots ; heads x future out-slots
    def endap(ends,side):
        if not ends: return {}
        M=np.array([[A[u,v] if side==0 else A[v,u] for v in F] for u in ends]); ri,ci=lsa(-M); return {ends[i]:M[i,j] for i,j in zip(ri,ci)}
    apT=endap(tails,0); apH=endap(heads,1)
    # full AP: rows tails+F, cols heads+F ; get assigned values
    rowsI=tails+F; colsI=heads+F; M=A[np.ix_(rowsI,colsI)].copy()
    M[:len(tails),:len(heads)]=-1e6
    for i,y in enumerate(F): M[len(tails)+i,len(heads)+i]=-1e6
    if M.shape[0]>M.shape[1]: M=np.hstack([M,np.full((M.shape[0],M.shape[0]-M.shape[1]),-50.)])
    elif M.shape[0]<M.shape[1]: M=np.vstack([M,np.full((M.shape[1]-M.shape[0],M.shape[1]),-50.)])
    ri,ci=lsa(-M); fa_row={rowsI[i]:M[i,j] for i,j in zip(ri,ci) if i<len(tails)}; fa_col={colsI[j]:M[i,j] for i,j in zip(ri,ci) if j<len(heads)}
    for side,ends in ((0,tails),(1,heads)):
        for u in ends:
            v=np.arange(x+1,min(n,u+D+1)); a=A[u,v] if side==0 else A[v,u]
            if len(a)<3: continue
            srt=np.sort(a)[::-1]
            # suitors: how many same-side ends value my best partner more than I do
            vb=v[np.argmax(a)]; others=[A[t,vb] if side==0 else A[vb,t] for t in ends if t!=u]; ns=sum(1 for z in others if z>srt[0])
            c=close[(side,u)]
            rows.append([side,u,x,x-u,c[1],c[2],c[3],srt[0],srt[1],srt[2],4*np.log(np.exp((a-srt[0])/4).sum())+srt[0],2*np.log(np.exp((a-srt[0])/2).sum())+srt[0],ns,(apT if side==0 else apH)[u],(fa_row if side==0 else fa_col)[u],len(ends),c[0]-x])
X=np.array(rows); names=['side','u','x','age','r','w','dreg','h1','h2','h3','sm4','sm2','nsuit','endAP','fullAP','nends','ttc']
col={k:i for i,k in enumerate(names)}
def fit(fs,tgt='r',show=True):
    M=np.column_stack([np.ones(len(X))]+[X[:,col[f]] for f in fs]); y=X[:,col[tgt]]; b=np.linalg.lstsq(M,y,rcond=None)[0]; e=y-M@b
    if show: print("  %-4s ~ %-34s resid sd %.2f  b %s"%(tgt,'+'.join(fs),e.std(),np.round(b,3)))
    return e.std()
print("samples",len(X),"sd r %.2f sd w %.2f sd dreg %.2f mean dreg %.2f"%(X[:,col['r']].std(),X[:,col['w']].std(),X[:,col['dreg']].std(),X[:,col['dreg']].mean()))
for tgt in ('r','w'):
    for fs in (['h1'],['h1','age'],['h1','h2','h3','age'],['sm4','age'],['sm2','age'],['h1','nsuit','age'],['endAP'],['endAP','age'],['fullAP'],['fullAP','age'],['h1','endAP','fullAP','age'],['h1','h2','h3','sm4','nsuit','endAP','fullAP','age']):
        fit(fs,tgt)
fit(['h1','age','nends'],'dreg'); fit(['age','ttc'],'dreg')
print(" corr(h1,r) %.3f corr(endAP,r) %.3f corr(fullAP,r) %.3f ; mean h1 %.1f endAP %.1f fullAP %.1f r %.1f w %.1f"%(np.corrcoef(X[:,col['h1']],X[:,col['r']])[0,1],np.corrcoef(X[:,col['endAP']],X[:,col['r']])[0,1],np.corrcoef(X[:,col['fullAP']],X[:,col['r']])[0,1],X[:,col['h1']].mean(),X[:,col['endAP']].mean(),X[:,col['fullAP']].mean(),X[:,col['r']].mean(),X[:,col['w']].mean()))
