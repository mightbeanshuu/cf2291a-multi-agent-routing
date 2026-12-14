#!/usr/bin/env python3
"""Static statistics of an instance, in the same definitions as the official probes (probe1-7),
plus the probe1 EDF-order score. usage: stats.py FILE...   (or import inst_stats)"""
import sys, math
import numpy as np

def read(path):
    tok = open(path).read().split()
    n = int(tok[0]); L = int(tok[1]); B = int(tok[2]); p = 3
    ag = np.array(tok[p:p+4*n], dtype=float).reshape(n, 4); p += 4*n
    S = np.array(tok[p:p+n*n], dtype=float).reshape(n, n); p += n*n
    R = np.array(tok[p:p+n*n], dtype=float).reshape(n, n); p += n*n
    m = int(tok[p]); p += 1
    E = np.array(tok[p:p+2*m], dtype=int).reshape(m, 2)-1; p += 2*m
    W = np.array(tok[p:p+2*n], dtype=int).reshape(n, 2)-1
    return dict(n=n, L=L, B=B, q=ag[:, 0], o=ag[:, 1].astype(np.int64), pin=ag[:, 2].astype(np.int64),
                pout=ag[:, 3].astype(np.int64), S=S, R=R, edges=E, W=W)

def cost(d, order):
    o = d['o'][order]; pin = d['pin'][order]
    T = d['L'] + np.concatenate(([0], np.cumsum(o)[:-1]))
    return int((pin*T).sum() + (d['pout'][order]*o).sum())

def score(d, order):
    n = d['n']; order = np.asarray(order); c = cost(d, order)
    if c > d['B']: return 0.0, c
    G = d['S'][order[:-1], order[1:]].sum(); E = d['R'][order[:-1], order[1:]].sum(); Q = d['q'].sum()
    U = Q + 100*(n-1)
    return 100*((Q+G)/U)*math.exp(-c/d['B'])*math.exp(-0.002*E), c

def smith(d): return np.array(sorted(range(d['n']), key=lambda u: d['o'][u]/d['pin'][u]))

def edf(d):
    n = d['n']; l = d['W'][:, 0].copy(); r = d['W'][:, 1].copy()
    out = [[] for _ in range(n)]; deg = [0]*n
    for u, v in d['edges']: out[u].append(v); deg[v] += 1
    top = [i for i in range(n) if deg[i] == 0]; t = 0
    while t < len(top):
        for v in out[top[t]]:
            deg[v] -= 1
            if deg[v] == 0: top.append(v)
        t += 1
    for u in top:
        for v in out[u]: l[v] = max(l[v], l[u]+1)
    for u in reversed(top):
        for v in out[u]: r[u] = min(r[u], r[v]-1)
    used = np.zeros(n, bool); p = []
    big = 10**9
    for t in range(n):
        key = np.where((~used) & (l <= t), r, big)
        a = int(np.argmin(key)); used[a] = True; p.append(a)
    return np.array(p)

def inst_stats(d):
    n = d['n']; S = d['S']; R = d['R']; off = ~np.eye(n, dtype=bool)
    s = S[off]; rr = R[off]; hi = s >= 50
    win = int(((d['W'][:, 0] > 0) | (d['W'][:, 1] < n-1)).sum())
    cs = cost(d, smith(d)); es, ec = score(d, edf(d))
    return dict(n=n, mn=len(d['edges'])/n, win=win/n, slack=d['B']/cs, meanS=s.mean(), meanR=rr.mean(),
                rowmax=S.max(axis=1).mean(), q=d['q'].mean(), f75=(s >= 75).mean(), f25=(s >= 25).mean(),
                Rhi=rr[hi].mean() if hi.any() else float('nan'), Rlo=rr[~hi].mean() if (~hi).any() else float('nan'),
                edf=es, edfCB=ec/d['B'])

FMT = '{n:4d} m/n={mn:4.1f} win={win:.2f} slack={slack:.3f} S={meanS:5.1f} R={meanR:.2f} rmax={rowmax:5.1f} q={q:5.1f} f75={f75:.3f} f25={f25:.3f} Rhi={Rhi:.2f} Rlo={Rlo:.2f} EDF={edf:6.2f} (C/B {edfCB:.3f})'
if __name__ == '__main__':
    for f in sys.argv[1:]: print(f.split('/')[-1], FMT.format(**inst_stats(read(f))))
