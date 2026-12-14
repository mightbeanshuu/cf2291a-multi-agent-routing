# gaps.py INSTANCE ORDER : in the insertion view (fragments kept in final-path order) how many future agents fill each interior gap, and is path order = ratio order?
import sys, numpy as np
from tr import load
n,B,Q,o,p,S,R,sm=load(sys.argv[1]); inv=np.argsort(sm)
rk=[int(inv[int(v)-1]) for v in open(sys.argv[2]).read().split()]
ks=[]; inv_pairs=0; tot_pairs=0; tailfut=[]; nfs=[]
for x in range(5,n-5,5):
    frs=[]; gaps=[]; k=0; cur=None; g=0
    for a in rk:
        if a<=x:
            if cur is None:
                cur=[a]; 
                if frs: gaps.append(g)
                g=0
            else: cur.append(a)
        else:
            if cur is not None: frs.append(cur); cur=None
            g+=1
    if cur is not None: frs.append(cur); g=0
    tailfut.append(g); ks+=gaps; nfs.append(len(frs))
    rat=[sum(o[a] for a in f)/sum(p[a] for a in f) for f in frs]
    for i in range(len(rat)-1):
        tot_pairs+=1; inv_pairs+= rat[i]>rat[i+1]
ks=np.array(ks)
print(sys.argv[2].split('/')[-1],"interior gaps sampled",len(ks),"future agents per gap: mean %.2f; share k=1 %.2f k=2 %.2f k=3 %.2f k>=4 %.2f; max %d"%(ks.mean(),(ks==1).mean(),(ks==2).mean(),(ks==3).mean(),(ks>=4).mean(),ks.max()),
      "| adjacent fragments out of ratio order: %.2f"%(inv_pairs/tot_pairs),"| mean fragments %.1f"%np.mean(nfs))
