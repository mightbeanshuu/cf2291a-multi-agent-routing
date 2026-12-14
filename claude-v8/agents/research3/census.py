# Census of non-reversing segment moves on a given order (research3).
#  (1) adjacent block exchange  A [B][C] E -> A C B E          (3 links, = or-opt / 3-exchange), all block lengths, span <= SPAN3
#  (2) double bridge            A [B][C][D] E -> A D C B E      (4 links), all block lengths, span <= SPAN4
# Scan uses the linearised objective at the current G (exact cost delta); candidates with positive delta are then rebuilt and checked exactly
# (windows, precedence, true objective log(Q+G) - C/B - 0.002E).
# usage: python3 -I census.py INSTANCE ORDER [SPAN3=160] [SPAN4=120]
import sys, math, numpy as np
sys.path.insert(0, '/private/tmp/claude-501/s/616620035818/scratchpad/r3')
def read(path):
    t = open(path).read().split(); it = iter(t)
    n = int(next(it)); L0 = float(next(it)); B = float(next(it))
    q = np.zeros(n); o = np.zeros(n); pin = np.zeros(n); pout = np.zeros(n)
    for i in range(n):
        q[i] = float(next(it)); o[i] = float(next(it)); pin[i] = float(next(it)); pout[i] = float(next(it))
    S = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
    R = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
    m = int(next(it)); E = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(m)]
    l = np.zeros(n, int); r = np.zeros(n, int)
    for i in range(n):
        l[i] = int(next(it)) - 1; r[i] = int(next(it)) - 1
    return n, L0, B, q, o, pin, pout, S, R, E, l, r
n, L0, B, q, o, pin, pout, S, R, E, lw, rw = read(sys.argv[1])
p = np.array([int(x) - 1 for x in open(sys.argv[2]).read().split()])
SPAN3 = int(sys.argv[3]) if len(sys.argv) > 3 else 160
SPAN4 = int(sys.argv[4]) if len(sys.argv) > 4 else 120
Q = q.sum()
def stats(od):
    T = L0; c = 0.0
    for a in od: c += pin[a] * T + pout[a] * o[a]; T += o[a]
    G = sum(S[od[k], od[k + 1]] for k in range(n - 1)); Ev = sum(R[od[k], od[k + 1]] for k in range(n - 1))
    return c, G, Ev
def valid(od):
    ps = np.zeros(n, int); ps[od] = np.arange(n)
    if (ps < lw).any() or (ps > rw).any(): return False
    return all(ps[u] < ps[v] for u, v in E)
C0, G0, E0 = stats(p); obj0 = math.log(Q + G0) - C0 / B - 0.002 * E0
assert valid(p)
w = S / (Q + G0) - 0.002 * R
PO = np.concatenate([[0.0], np.cumsum(o[p])]); PP = np.concatenate([[0.0], np.cumsum(pin[p])])
lk = np.array([w[p[k - 1], p[k]] for k in range(1, n)])     # lk[k-1] = link into position k
def linkin(k):   # existing link value into position k (0 if k==0 or k==n)
    return lk[k - 1] if 0 < k < n else 0.0
cands = []
# (1) block exchange: B=[i,j) C=[j,k)
cnt3 = 0; best3 = -1e9
for i in range(n - 1):
    for j in range(i + 1, min(n, i + SPAN3)):
        ks = np.arange(j + 1, min(n, i + SPAN3) + 1)
        OB = PO[j] - PO[i]; PB = PP[j] - PP[i]; OC = PO[ks] - PO[j]; PC = PP[ks] - PP[j]
        dC = OC * PB - OB * PC
        d = w[p[ks - 1], p[i]] - linkin(j)
        if i > 0: d = d + w[p[i - 1], p[j]] - linkin(i)
        kk = np.minimum(ks, n - 1)
        d = d + np.where(ks < n, w[p[j - 1], p[kk]] - np.where(ks < n, lk[np.minimum(ks - 1, n - 2)], 0.0), 0.0)
        d = d - dC / B
        pos = np.nonzero(d > 1e-9)[0]
        cnt3 += len(pos)
        if len(d): best3 = max(best3, d.max())
        for t in pos[:3]: cands.append((float(d[t]), 3, i, j, int(ks[t]), 0))
# (2) double bridge: B=[i,j) C=[j,k) D=[k,l)
cnt4 = 0; best4 = -1e9
for i in range(n - 3):
    hi = min(n, i + SPAN4)
    for j in range(i + 1, hi - 1):
        ks = np.arange(j + 1, hi)            # k
        ls = np.arange(j + 2, hi + 1)        # l (may equal n)
        if len(ks) == 0 or len(ls) == 0: continue
        OB = PO[j] - PO[i]; PB = PP[j] - PP[i]
        OCk = PO[ks] - PO[j]; PCk = PP[ks] - PP[j]
        a = w[p[ks - 1], p[i]] - lk[ks - 1]                 # new C_end->B_start minus old link into k
        if i > 0: a = a + w[p[i - 1], p[ks]]
        ll = np.minimum(ls, n - 1)
        b = w[p[ls - 1], p[j]] + np.where(ls < n, w[p[j - 1], p[ll]] - lk[np.minimum(ls - 1, n - 2)], 0.0)
        const = -linkin(j) - (linkin(i) if i > 0 else 0.0)
        OD = PO[ls][None, :] - PO[ks][:, None]; PD = PP[ls][None, :] - PP[ks][:, None]
        dC = OD * (PCk[:, None] + PB) + (OCk * PB)[:, None] - OB * (PCk[:, None] + PD) - OCk[:, None] * PD
        d = a[:, None] + b[None, :] + const - dC / B
        d[ks[:, None] >= ls[None, :]] = -1e9
        pos = np.argwhere(d > 1e-9)
        cnt4 += len(pos)
        best4 = max(best4, d.max())
        for kk_, ll_ in pos[:3]: cands.append((float(d[kk_, ll_]), 4, i, j, int(ks[kk_]), int(ls[ll_])))
print(f"n={n} obj0={obj0:.6f} scan: block-exchange positives={cnt3} best={best3:+.6f} | double-bridge positives={cnt4} best={best4:+.6f}")
cands.sort(reverse=True)
ok = 0; bestTrue = 0.0; shown = 0; rej_valid = 0; rej_budget = 0; rej_true = 0
for d, typ, i, j, k, l in cands[:400]:
    if typ == 3: od = np.concatenate([p[:i], p[j:k], p[i:j], p[k:]])
    else: od = np.concatenate([p[:i], p[k:l], p[j:k], p[i:j], p[l:]])
    if not valid(od): rej_valid += 1; continue
    C1, G1, E1 = stats(od)
    if C1 > B: rej_budget += 1; continue
    t = math.log(Q + G1) - C1 / B - 0.002 * E1 - obj0
    if t <= 1e-9: rej_true += 1
    if t > 1e-9:
        ok += 1; bestTrue = max(bestTrue, t)
        if shown < 3: print(f"  feasible improving: type{typ} i={i} j={j} k={k} l={l} lin={d:+.6f} true={t:+.6f}"); shown += 1
print(f"rejected: window/precedence={rej_valid} budget={rej_budget} not-improving-in-true-objective={rej_true}")
print(f"feasible improving moves among top {min(400,len(cands))} candidates: {ok}; best true gain {bestTrue:+.6f} (relative score)")
