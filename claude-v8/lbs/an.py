import sys,math,numpy as np
D=sys.argv[1];C=sys.argv[2]
L=open(D).read().split('\n');invB=float(L[0].split()[1])
info={}
for l in L[1:]:
    if '|' not in l: continue
    a=l.split('|')[0].split(); info[int(a[0])]=(float(a[1]),float(a[2])*invB,float(a[3]),int(a[5]))
keys=sorted(((v[0]-v[1]+v[2]),i) for i,v in info.items())[::-1]; rk={i:r for r,(k,i) in enumerate(keys)}
rows=[]
for l in open(C):
    a=l.split()
    if len(a)<3 or 'valid' in a[2]: continue
    i=int(a[0]); s=float(a[2]); v=info[i]; rows.append((rk[i],v[0]-v[1]+v[2],v[0],v[1],v[2],v[3],math.log(s),s))
rows.sort()
x=np.array(rows)
print('n',len(rows),'corr(key, log score) %.3f'%np.corrcoef(x[:,1],x[:,6])[0,1])
def spearmanr(a,b):
    import numpy as np
    class R: pass
    r=R(); r.correlation=np.corrcoef(np.argsort(np.argsort(a)),np.argsort(np.argsort(b)))[0,1]; return r
print('spearman %.3f'%spearmanr(x[:,1],x[:,6]).correlation)
for r in rows[:15]: print('rank %4d key %.5f score %.4f minRank %d'%(r[0],r[1],r[7],r[5]))
print('...'); best=max(rows,key=lambda r:r[7]); print('best completion: rank',best[0],'score %.4f'%best[7])
top=sorted(rows,key=lambda r:-r[7])[:10]; print('top10 completions ranks:',[t[0] for t in top],['%.3f'%t[7] for t in top])
# components: regress log score on val, cost, H
A=np.c_[x[:,2],x[:,3],x[:,4],np.ones(len(x))]; c,*_=np.linalg.lstsq(A,x[:,6],rcond=None); pr=A@c
print('fit coef val %.3f cost %.3f H %.3f  r %.3f (key r %.3f)'%(c[0],c[1],c[2],np.corrcoef(pr,x[:,6])[0,1],np.corrcoef(x[:,1],x[:,6])[0,1]))
