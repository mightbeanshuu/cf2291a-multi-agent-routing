#!/usr/bin/env python3
# coef.py FEAT[,FEAT] [--fam] : natural-unit coefficients (group-demeaned OLS of y on pm + feats), per family, + Spearman CV gain
import sys, numpy as np
feats=sys.argv[1].split(','); sys.argv=[sys.argv[0]]+sys.argv[2:]
import fit as F
from quick import sp
nm=F.nm; pi=nm.index('pm'); idx=[nm.index(k) for k in feats]
for fam in ['dense','prec','win','sparse','ALL']:
    for nmG,G in (('TR',F.TR),('HO',F.HO)):
        G2=[g for g in G if fam=='ALL' or g['fam']==fam]
        if not G2: continue
        X=np.vstack([g['X'][:,[pi]+idx]-g['X'][:,[pi]+idx].mean(0) for g in G2]);y=np.concatenate([g['y']-g['y'].mean() for g in G2])
        c=np.linalg.lstsq(X,y,rcond=None)[0]
        c1=np.linalg.lstsq(X[:,1:],y-X[:,0],rcond=None)[0]   # pm coefficient fixed 1
        r0=np.mean([sp(g['X'][:,pi],g['y']) for g in G2]); r1=np.mean([sp(g['X'][:,pi]+g['X'][:,idx]@c1,g['y']) for g in G2])
        print('%-6s %s groups %3d  free: pm %.3f %s | pm=1: %s | rho %.3f -> %.3f (in-sample)'%(fam,nmG,len(G2),c[0],' '.join('%s %.3g'%(k,v) for k,v in zip(feats,c[1:])),' '.join('%s %.3g'%(k,v) for k,v in zip(feats,c1)),r0,r1))
