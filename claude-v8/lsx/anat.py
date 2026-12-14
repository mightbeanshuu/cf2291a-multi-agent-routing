# anat.py INST ORDER... : anatomy of orders: score, mean S, mean R, regret/B, mean |pos - smith rank|, succ-rank histogram
import sys, numpy as np, math
def load(f):
    t = open(f).read().split()
    n, L0, B = int(t[0]), int(t[1]), float(t[2]); k = 3
    A = np.array(t[k:k + 4 * n], dtype=float).reshape(n, 4); k += 4 * n
    S = np.array(t[k:k + n * n], dtype=float).reshape(n, n); k += n * n
    R = np.array(t[k:k + n * n], dtype=float).reshape(n, n); k += n * n
    m = int(t[k]); k += 1 + 2 * m
    return n, L0, B, A, S, R
n, L0, B, A, S, R = load(sys.argv[1])
Q, O, pin, pout = A[:, 0].sum(), A[:, 1], A[:, 2], A[:, 3]
def cost(p):
    T = L0; c = 0
    for a in p: c += pin[a] * T + pout[a] * O[a]; T += O[a]
    return c
sm = sorted(range(n), key=lambda a: (O[a] / pin[a]))
cs = cost(sm); rk = np.empty(n, int); rk[sm] = np.arange(n)
for f in sys.argv[2:]:
    p = [int(x) - 1 for x in open(f).read().split()]
    G = sum(S[p[k], p[k + 1]] for k in range(n - 1)); E = sum(R[p[k], p[k + 1]] for k in range(n - 1)); C = cost(p)
    sc = 100 * (Q + G) / (Q + 100 * (n - 1)) * math.exp(-C / B) * math.exp(-.002 * E)
    lam = .002 * (Q + G); W = S - lam * R
    rks = []
    for k in range(n - 1):
        a, b = p[k], p[k + 1]; row = W[a]; rks.append(int((row > row[b]).sum()))
    rks = np.array(rks)
    disp = np.mean([abs(k - rk[p[k]]) for k in range(n)])
    print('%-40s sc %.4f S %.2f R %.4f W %.2f reg/B %.4f disp %.1f rank<=0 %.2f <=2 %.2f <=5 %.2f <=10 %.2f med %d' % (
        f[-40:], sc, G / (n - 1), E / (n - 1), (G - lam * E) / (n - 1), (C - cs) / B, disp,
        (rks <= 0).mean(), (rks <= 2).mean(), (rks <= 5).mean(), (rks <= 10).mean(), np.median(rks)))
