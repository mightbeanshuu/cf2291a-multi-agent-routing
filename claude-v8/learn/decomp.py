import sys,numpy as np
sys.argv=[sys.argv[0]]+sys.argv[1:]
import fit as F
from quick import sp
nm=F.nm
for fam in ['dense','prec','win','sparse','ALL']:
  for tag,G in (('TR',F.TR),('HO',F.HO)):
    G2=[g for g in G if fam=='ALL' or g['fam']==fam]
    if not G2: continue
    cols=['val_st','cost','hb','true_lin','uinv']
    ix=[nm.index(c) for c in cols]
    X=np.vstack([g['X'][:,ix]-g['X'][:,ix].mean(0) for g in G2]);y=np.concatenate([g['y']-g['y'].mean() for g in G2])
    c=np.linalg.lstsq(X[:,:3],y,rcond=None)[0];c2=np.linalg.lstsq(X,y,rcond=None)[0]
    chk=np.mean([sp(g['X'][:,ix[0]]+g['X'][:,ix[1]]+g['X'][:,ix[2]],g['X'][:,nm.index('pm')]) for g in G2])
    print('%-6s %s val %.2f cost %.2f H %.2f || +true_lin,uinv: %s  (rho(sum,pm) %.2f)'%(fam,tag,*c,' '.join('%s %.3g'%(a,b) for a,b in zip(cols,c2)),chk))
