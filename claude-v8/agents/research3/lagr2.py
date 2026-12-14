# Position-layered Lagrangian relaxation (state-space relaxation: drop the "placed set", price agents) for 2291A.
# usage: python3 -I lagr.py INSTANCE ORDER [iters=150] [mode=rig|cal] [alpha=0.5]
#  rig: regret lower bound  alpha*sum f+_j(pos) + (1-alpha)*sum f-_j(pos)   (valid for every alpha in [0,1])
#  cal: calibrated surrogate kappa * (sum of inv(j,x) over ranks crossed), kappa fitted on the given order (NOT a bound)
import sys, math, time
import numpy as np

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

def main():
    inst, ordf = sys.argv[1], sys.argv[2]
    iters = int(sys.argv[3]) if len(sys.argv) > 3 else 150
    mode = sys.argv[4] if len(sys.argv) > 4 else 'rig'
    alpha = float(sys.argv[5]) if len(sys.argv) > 5 else 0.5
    mu = float(sys.argv[6]) if len(sys.argv) > 6 else 0.0   # multiplier of the hard budget: regret <= B - C_smith
    n, L0, B, q, o, pin, pout, S, R, E, l, r = read(inst)
    order = [int(x) - 1 for x in open(ordf).read().split()]
    assert sorted(order) == list(range(n))
    Q = q.sum()
    # transitive closure, tightened windows
    A = np.zeros((n, n), bool)
    for u, v in E: A[u, v] = True
    reach = A.copy()
    while True:
        nr = reach | ((reach.astype(np.float32) @ reach.astype(np.float32)) > 0)
        if (nr == reach).all(): break
        reach = nr
    anc = reach.sum(0); des = reach.sum(1)
    l = np.maximum(l, anc); r = np.minimum(r, n - 1 - des)
    for _ in range(n):
        ch = False
        for u, v in E:
            if l[v] < l[u] + 1: l[v] = l[u] + 1; ch = True
            if r[u] > r[v] - 1: r[u] = r[v] - 1; ch = True
        if not ch: break
    # Smith order
    import functools
    sm = sorted(range(n), key=functools.cmp_to_key(lambda a, b: -1 if o[a] * pin[b] < o[b] * pin[a] else (1 if o[a] * pin[b] > o[b] * pin[a] else a - b)))
    rk = np.zeros(n, int)
    for t, a in enumerate(sm): rk[a] = t
    def cost(od):
        T = L0; c = 0.0
        for a in od:
            c += pin[a] * T + pout[a] * o[a]; T += o[a]
        return c
    Csm = cost(sm); Cour = cost(order)
    G0 = sum(S[order[k], order[k + 1]] for k in range(n - 1)); E0 = sum(R[order[k], order[k + 1]] for k in range(n - 1))
    ours = math.log(Q + G0) - Cour / B - 0.002 * E0
    D = Q + G0
    w = S / D - 0.002 * R
    np.fill_diagonal(w, -1e9)
    w[reach.T] = -1e9          # arc i->j forbidden if j must precede i (reach[j,i])
    inv = np.abs(np.outer(o, pin) - np.outer(pin, o))   # inv[i,j] = |o_i pin_j - o_j pin_i|
    pos = np.arange(n)
    # position cost c[j,p] (in units of B)
    c = np.zeros((n, n))
    if mode == 'rig':
        for j in range(n):
            rj = rk[j]
            up = np.sort(inv[j, [x for x in range(n) if rk[x] > rj]]); dn = np.sort(inv[j, [x for x in range(n) if rk[x] < rj]])
            cu = np.concatenate([[0.0], np.cumsum(up)]); cd = np.concatenate([[0.0], np.cumsum(dn)])
            for p in range(n):
                d = p - rj
                c[j, p] = alpha * cu[d] if d >= 0 else (1 - alpha) * cd[-d]
        kappa = None
    else:
        invr = inv[np.ix_(sm, sm)]          # in rank space
        for j in range(n):
            rj = rk[j]
            row = invr[rj]
            cu = np.concatenate([[0.0], np.cumsum(row[rj + 1:])]); cd = np.concatenate([[0.0], np.cumsum(row[:rj][::-1])])
            for p in range(n):
                d = p - rj
                c[j, p] = cu[d] if d >= 0 else cd[-d]
        tot = sum(c[a, k] for k, a in enumerate(order))
        kappa = (Cour - Csm) / tot if tot > 0 else 1.0
        c *= kappa
    c /= B
    c *= (1.0 + mu)
    allowed = (pos[None, :] >= l[:, None]) & (pos[None, :] <= r[:, None])
    relax_reg_ours = sum(c[a, k] for k, a in enumerate(order))
    Vours = sum(w[order[k], order[k + 1]] for k in range(n - 1)) - relax_reg_ours     # relaxed value of our order (>= its true linearised value)
    const = math.log(D) - G0 / D - Csm / B + mu * (B - Csm) / B
    print(f'mu={mu} room/B={(B-Csm)/B:.5f} our_regret/room={(Cour-Csm)/max(B-Csm,1e-9):.3f}')
    print(f"n={n} ours_true={ours:.5f} regret/B={(Cour-Csm)/B:.5f} relaxed_regret/B={relax_reg_ours:.5f} kappa={kappa} G={G0:.1f} E={E0:.2f}")
    NEG = -1e18
    lam = np.zeros(n)
    best = 1e18; t0 = time.time(); theta = 1.0; stall = 0
    node = np.where(allowed, -c, NEG)       # [j,p]
    for itn in range(iters):
        F = node[:, 0] - lam
        arg = np.zeros((n, n), np.int32)
        for p in range(1, n):
            M = F[:, None] + w
            a = M.argmax(0); arg[p] = a
            F = M[a, np.arange(n)] + node[:, p] - lam
            F = np.where(node[:, p] > NEG / 2, F, NEG)
        j = int(F.argmax()); Lval = F[j] + lam.sum()
        vis = np.zeros(n)
        for p in range(n - 1, -1, -1):
            vis[j] += 1
            if p: j = arg[p][j]
        UB = const + Lval
        if UB < best - 1e-9: best = UB; stall = 0
        else:
            stall += 1
            if stall >= 8: theta *= 0.7; stall = 0
        g = vis - 1.0
        nd = int((vis == 1).sum())
        if itn % 10 == 0 or itn == iters - 1:
            print(f"it {itn:3d} UB={UB:.5f} best={best:.5f} gap_best={best-ours:+.5f} distinct={int((vis>0).sum())} once={nd} maxvis={int(vis.max())} t={time.time()-t0:.0f}s", flush=True)
        gg = (g * g).sum()
        if gg == 0: print("feasible walk -> optimal for the relaxed objective"); break
        step = theta * max(Lval - Vours, 1e-6) / gg
        lam += step * g
    print(f"RESULT mu={mu} mode={mode} alpha={alpha} ours={ours:.5f} UB={best:.5f} gap={best-ours:+.5f} slack_from_regret_relaxation={(Cour-Csm)/B-relax_reg_ours:+.5f}")

main()
