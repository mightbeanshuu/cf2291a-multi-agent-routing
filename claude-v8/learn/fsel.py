#!/usr/bin/env python3
# fsel.py : greedy forward feature selection, 6-fold CV by instance on TRAIN (+ optional holdout report)
import sys, numpy as np, glob, random
sys.argv=[sys.argv[0]]+sys.argv[1:]
import fit as F
from quick import sp
TR=F.TR; nm=F.nm; pi=nm.index('pm')
cands=[k for k in nm if k not in F.EXCL]
inst=sorted(set(g['f'] for g in TR)); random.Random(1).shuffle(inst); fold={f:i%6 for i,f in enumerate(inst)}
def design(G,feats):
    idx=[nm.index(k) for k in feats];Xs=[];ys=[]
    for g in G:
        X=g['X'][:,[pi]+idx];X=X-X.mean(0);y=g['y']-g['y'].mean();s=y.std()+1e-12;Xs.append(X/s);ys.append(y/s)
    return np.vstack(Xs),np.concatenate(ys)
def fitw(G,feats,lam=1e-3):
    X,y=design(G,feats);sd=X.std(0)+1e-12;Z=X/sd;A=Z.T@Z+lam*len(y)*np.eye(Z.shape[1]);A[0,0]-=lam*len(y);return np.linalg.solve(A,Z.T@y)/sd
def score(G,feats,w):
    idx=[nm.index(k) for k in feats];return np.mean([sp(g['X'][:,[pi]+idx]@w,g['y']) for g in G])
def cv(feats):
    r=[]
    for k in range(6):
        tr=[g for g in TR if fold[g['f']]!=k];te=[g for g in TR if fold[g['f']]==k]
        w=fitw(tr,feats);r+= [sp(g['X'][:,[pi]+[nm.index(x) for x in feats]]@w,g['y']) for g in te]
    return np.mean(r)
import os
cur=[x for x in os.environ.get('FSTART','').split(',') if x];best=cv(cur);print('base',round(best,4))
for step in range(10):
    res=sorted(((cv(cur+[c]),c) for c in cands if c not in cur),reverse=True)
    if res[0][0]<best+0.003:break
    best,c=res[0];cur.append(c);print(step,c,round(best,4),' next:',' '.join('%s %.3f'%(b,a) for a,b in res[1:5]),flush=True)
print('SELECTED',','.join(cur))
