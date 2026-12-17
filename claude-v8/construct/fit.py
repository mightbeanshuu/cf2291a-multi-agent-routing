#!/usr/bin/env python3
# fit.py GLOG... : learned linear key correction from ghost feature dumps (F lines; tag 0 = H (16x path), 1 = L (1x path), 2 = sample).
# Pairs: (H, L) at every level (final H > L), and (H, sampled state that outranks H) at contested levels.
# Leave-one-instance-out logistic fit on feature differences with the base key difference as offset.
import sys, math, random
import numpy as np
FE = ['V', 'C', 'Hin', 'Hout', 'ag', 'mrRel', 'tRel', 'holes', 'mx', 'step', 'rate', 'last']
def load(fn):
    lv = {}
    for line in open(fn):
        if not line.startswith('F '): continue
        a = line.split(); k, tag = int(a[1]), int(a[2]); d = dict(zip(a[3::2], map(float, a[4::2])))
        lv.setdefault(k, {0: None, 1: None, 2: []})
        if tag == 2: lv[k][2].append(d)
        else: lv[k][tag] = d
    return lv
data = {fn.split('/')[-1].split('_w')[0]: load(fn) for fn in sys.argv[1:]}
def pairs(lv, kind):
    X, off = [], []
    for k, e in lv.items():
        H = e[0]
        if H is None: continue
        others = [e[1]] if kind == 'L' else [s for s in e[2] if s['K'] > H['K']]
        for o in others:
            if o is None: continue
            if all(abs(H[f] - o[f]) < 1e-12 for f in ('V', 'C')): continue
            X.append([H[f] - o[f] for f in FE]); off.append(H['K'] - o['K'])
    return np.array(X).reshape(-1, len(FE)), np.array(off)
# feature scales (normalise so weights are comparable)
allX = np.vstack([pairs(lv, 'L')[0] for lv in data.values()] + [pairs(lv, 'S')[0] for lv in data.values() if len(pairs(lv, 'S')[0])])
sc = allX.std(0) + 1e-12
offsc = np.concatenate([pairs(lv, 'L')[1] for lv in data.values()]).std()
def fit(X, off, feats, l2=1.0, it=400):
    idx = [FE.index(f) for f in feats]; Z = X[:, idx] / sc[idx]; o = off / offsc
    w = np.zeros(len(idx))
    for _ in range(it):  # Newton on logistic loss log(1+exp(-(o + Z w))) + l2/2 |w|^2
        m = o + Z @ w; p = 1 / (1 + np.exp(np.clip(m, -30, 30)))  # p = sigma(-m)
        g = -(Z * p[:, None]).sum(0) + l2 * w
        Hs = (Z * (p * (1 - p))[:, None]).T @ Z + l2 * np.eye(len(idx))
        w -= np.linalg.solve(Hs, g)
    return w, idx
def acc(X, off, w, idx):
    Z = X[:, idx] / sc[idx]; m = off / offsc + Z @ w
    return (m > 0).mean(), ((off > 0).mean())
for kind in ('L', 'S'):
    for feats in (['V', 'C', 'Hin', 'Hout'], ['holes', 'mrRel', 'tRel', 'mx'], ['step', 'rate', 'last'], FE):
        res = []; ws = []
        for hold in data:
            tr = [pairs(data[i], kind) for i in data if i != hold]
            tr = [t for t in tr if len(t[1])]
            if not tr: continue
            X = np.vstack([t[0] for t in tr]); off = np.concatenate([t[1] for t in tr])
            w, idx = fit(X, off, feats); ws.append(w)
            Xt, ot = pairs(data[hold], kind)
            if len(ot) == 0: continue
            a1, a0 = acc(Xt, ot, w, idx); res.append((hold, a0, a1, len(ot)))
        wm = np.mean(ws, 0); wsd = np.std(ws, 0)
        print('%s pairs, feats %s: held-out frac(H ranked above) base %.3f -> fit %.3f | improved on %d/%d insts | w(mean+-sd) %s' % (
            kind, '+'.join(feats), np.mean([r[1] for r in res]), np.mean([r[2] for r in res]), sum(r[2] > r[1] + 1e-9 for r in res), len(res),
            ' '.join('%s %+.2f+-%.2f' % (f, a, b) for f, a, b in zip(feats, wm, wsd))))
        print('    per inst: ' + ' '.join('%s %.2f->%.2f(n%d)' % r for r in res))
