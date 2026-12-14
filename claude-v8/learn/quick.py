#!/usr/bin/env python3
# quick.py NPZ... : per (file,depth) Spearman of pm / label reliability / single features vs label
import sys, numpy as np
def rk(a):
    o = np.argsort(a, kind='stable'); r = np.empty(len(a)); r[o] = np.arange(len(a))
    # average ties
    u, inv, c = np.unique(a, return_inverse=True, return_counts=True)
    s = np.zeros(len(u)); np.add.at(s, inv, r); return (s/c)[inv]
def sp(a, b):
    a = rk(a); b = rk(b); a = a-a.mean(); b = b-b.mean(); d = np.sqrt((a*a).sum()*(b*b).sum())
    return (a*b).sum()/d if d > 0 else 0.0
if __name__ == '__main__':
  for f in sys.argv[1:]:
    z = np.load(f); X, Y, D = z['X'], z['Y'], z['D']; nm = list(z['names']); ln = list(z['lnames'])
    for d in sorted(set(D)):
        m = D == d; y = Y[m, -1]; pm = X[m, nm.index('pm')]
        res = y-pm
        s = ' '.join('%s%+.2f' % (k[:6], sp(X[m, i], res)) for i, k in enumerate(nm) if k not in ('pm',))
        print('%s d%3d N%3d rho(pm,y)%+.2f rel%+.2f | top1 %.5f best %.5f mean %.5f | res: %s' % (f.split('/')[-1][:12], d, m.sum(), sp(pm, y), sp(Y[m, 0], y), y[0]-y.mean(), y.max()-y.mean(), y.mean(), s))
