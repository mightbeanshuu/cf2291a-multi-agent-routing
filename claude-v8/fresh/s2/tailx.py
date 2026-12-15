#!/usr/bin/env python3
"""Tail re-solve with set exchange (headroom probe for sparse end depletion).
usage: tailx.py IN ORDER T NX SPAN OUTSUB OUTMAP
 T = tail length kept in the pool, NX = extra agents pulled from positions [n-T-SPAN, n-T) with the smallest removal loss.
Writes a sub-instance (anchor agent first, fixed at position 1) and a map file to rebuild the full order."""
import sys
import numpy as np
exec(open(__file__.replace('tailx.py', 'ana.py')).read().split("f=sys.argv[1]")[0])
inp, ordf, T, NX, SPAN, outsub, outmap = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), int(sys.argv[5]), sys.argv[6], sys.argv[7]
n, L0, B, A, S, R, E, W = load(inp)
Q, O, pin, pout = A.T
p = [int(x) - 1 for x in open(ordf).read().split()]
G = sum(S[a, b] for a, b in zip(p[:-1], p[1:]))
kr = .002 * (Q.sum() + G)
Wv = S - kr * R
k = n - T
pref = p[:k]
# greedy pick of NX agents with the smallest removal loss from positions [k-SPAN, k-1) (never the last prefix agent)
X = []
import os
MODE = int(os.environ.get('TX_MODE', '0'))
tailset = np.array(p[k:])
cur = list(pref)
for _ in range(NX):
    best = None
    lo = max(1, len(cur) - SPAN)
    for i in range(lo, len(cur) - 1):
        a, x, b = cur[i - 1], cur[i], cur[i + 1]
        if W[x][1] < n - T - NX + 1: continue
        if any(j < W[cur[j]][0] for j in range(i + 1, len(cur))): continue
        loss = Wv[a, x] + Wv[x, b] - Wv[a, b]
        if MODE: loss -= .5 * (Wv[x, tailset].max() + Wv[tailset, x].max())
        if best is None or loss < best[0]:
            best = (loss, i)
    X.append(cur[best[1]])
    del cur[best[1]]
pref = cur
pool = X + p[k:]
anchor = pref[-1]
P = len(pref)  # 1-based global position of anchor
prefO = sum(O[u] for u in pref[:-1])
Gp = sum(S[a, b] for a, b in zip(pref[:-1], pref[1:]))
Ep = sum(R[a, b] for a, b in zip(pref[:-1], pref[1:]))
sub = [anchor] + pool
m = len(sub)
with open(outsub, 'w') as f:
    f.write('%d %d %d\n' % (m, int(L0 + prefO), int(B)))
    for j, u in enumerate(sub):
        q = (Q.sum() + Gp) / 1.0 if j == 0 else 0.0
        f.write('%.3f %d %d %d\n' % (min(q, 1e9), int(O[u]), int(pin[u]), int(pout[u])))
    for M in (S, R):
        for u in sub:
            f.write(' '.join('%.3f' % M[u, v] for v in sub) + '\n')
    f.write('0\n')
    for j, u in enumerate(sub):
        if j == 0:
            f.write('1 1\n')
        else:
            l, r = W[u]
            l2 = max(2, l - (P - 1)); r2 = min(m, r - (P - 1))
            if l2 > r2:
                sys.exit('window infeasible for agent %d' % u)
            f.write('%d %d\n' % (l2, r2))
with open(outmap, 'w') as f:
    f.write(' '.join(str(u) for u in pref[:-1]) + '\n')
    f.write(' '.join(str(u) for u in sub) + '\n')
print('pool', len(pool), 'X', len(X), 'Qsub %.1f' % (Q.sum() + Gp), file=sys.stderr)
