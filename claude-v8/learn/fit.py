#!/usr/bin/env python3
# fit.py [--fam F] [--feat a,b,..] [--lab C1500] : group-demeaned ridge on train npz, Spearman per (instance,depth) on holdout npz
import sys, glob, numpy as np, argparse
from quick import sp
ap = argparse.ArgumentParser(); ap.add_argument('--fam', default=''); ap.add_argument('--feat', default=''); ap.add_argument('--lab', default='C1500')
ap.add_argument('--lam', type=float, default=1.0); ap.add_argument('--depth', default=''); ap.add_argument('--v', action='store_true')
a = ap.parse_args()
def fam(name):
    b = name.split('/')[-1]
    for k, v in {'d': 'dense', 'm': 'prec', 'w': 'win', 's': 'sparse'}.items():
        if b.split('_')[1].startswith(k) and not b.startswith('mirror7'): return v
    t = int(b.split('_t')[1][:2])
    if t in (1, 2, 11, 14, 15, 13): return 'dense'
    if t in (3, 4, 9, 16, 17, 22): return 'win'
    if t in (5, 8, 12, 18, 21, 25): return 'prec'
    if t in (10, 23): return 'sparse'
    return 'other'
EXCL = {'rank', 'rlog', 'kept', 'winov', 'pm'}
def load(pat):
    G = []
    for f in sorted(glob.glob(pat)):
        z = np.load(f); nm = list(z['names']); ln = list(z['lnames'])
        lab = a.lab if a.lab in ln else ('C3000' if 'C3000' in ln else None)
        if lab is None: continue
        if a.fam and fam(f) not in a.fam.split(','): continue
        X, Y, D = z['X'], z['Y'][:, ln.index(lab)], z['D']; n = int(z['n'])
        for i, d in enumerate(sorted(set(D))):
            if a.depth and str(i) not in a.depth.split(','): continue
            m = D == d
            if m.sum() < 8: continue
            G.append(dict(f=f, d=d, X=X[m], y=Y[m], nm=nm, fam=fam(f), rel=sp(z['Y'][m, 1-ln.index(lab)], Y[m])))
    return G
TR = load('npz/retune_*.npz')+load('npz/win_*.npz')+load('npz/fam_*.npz')
HO = load('npz/mirror7_*.npz')
nm = TR[0]['nm']
feats = [k for k in nm if k not in EXCL] if not a.feat else a.feat.split(',')
fi = [nm.index(k) for k in feats]; pi = nm.index('pm')
def mats(G):
    Xs, ys = [], []
    for g in G:
        X = g['X'][:, fi]; X = X-X.mean(0); y = g['y']-g['y'].mean(); p = g['X'][:, pi]-g['X'][:, pi].mean()
        # scale per group by the label spread so every group counts the same
        s = y.std()+1e-12
        Xs.append(np.column_stack([p, X])/s); ys.append(y/s)
    return np.vstack(Xs), np.concatenate(ys)
Xt, yt = mats(TR)
sd = Xt.std(0)+1e-12
Z = Xt/sd
A = Z.T@Z+a.lam*len(yt)*1e-3*np.eye(Z.shape[1]); A[0, 0] -= a.lam*len(yt)*1e-3   # no ridge on pm
w = np.linalg.solve(A, Z.T@yt)/sd
def evalG(G, tag):
    r0, r1, gain0, gain1 = [], [], [], []
    byfam = {}
    for g in G:
        p = g['X'][:, pi]; sc = np.column_stack([p, g['X'][:, fi]])@w
        a0, a1 = sp(p, g['y']), sp(sc, g['y'])
        r0.append(a0); r1.append(a1)
        # top-pick value vs mean (in 1e-3 objective units = 0.1 %)
        k0 = np.argmax(p); k1 = np.argmax(sc)
        byfam.setdefault(g['fam'], []).append((a0, a1, (g['y'][k1]-g['y'][k0])*1e3, g['rel']))
    print('%s groups %d  rho pm mean %.3f med %.3f | model mean %.3f med %.3f' % (tag, len(r0), np.mean(r0), np.median(r0), np.mean(r1), np.median(r1)))
    for k, v in sorted(byfam.items()):
        v = np.array(v); print('   %-7s n%3d rho pm %.3f model %.3f  d(top-pick) %+.3f e-3  rel %.2f' % (k, len(v), v[:, 0].mean(), v[:, 1].mean(), v[:, 2].mean(), v[:, 3].mean()))
evalG(TR, 'TRAIN'); evalG(HO, 'HOLD ')
if a.v:
    print('weights (std-units):', ' '.join('%s %+.2f' % (k, x*s) for k, x, s in zip(['pm']+feats, w, sd)))
