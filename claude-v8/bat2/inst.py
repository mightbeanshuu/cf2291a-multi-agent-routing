"""Instance utilities for bat2: load, score, reverse, overlap."""
import numpy as np, math, sys

class Inst:
    pass

def load(path):
    t = open(path).read().split()
    it = iter(t)
    I = Inst()
    n = int(next(it)); I.n = n; I.L = int(next(it)); I.B = int(next(it))
    a = np.array([float(next(it)) for _ in range(4 * n)]).reshape(n, 4)
    I.q = a[:, 0]; I.o = a[:, 1].astype(np.int64); I.pin = a[:, 2].astype(np.int64); I.pout = a[:, 3].astype(np.int64)
    I.qraw = [None] * n
    I.S = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
    I.R = np.array([float(next(it)) for _ in range(n * n)]).reshape(n, n)
    m = int(next(it)); I.E = [(int(next(it)) - 1, int(next(it)) - 1) for _ in range(m)]
    I.l = []; I.r = []
    for _ in range(n):
        I.l.append(int(next(it)) - 1); I.r.append(int(next(it)) - 1)
    I.Q = float(I.q.sum()); I.U = I.Q + 100 * (n - 1)
    I.tok = t
    return I

def read_order(path):
    return [int(x) - 1 for x in open(path).read().split()]

def evaluate(I, p):
    n = I.n
    if sorted(p) != list(range(n)):
        return None
    pos = [0] * n
    for k, u in enumerate(p): pos[u] = k
    for u in range(n):
        if pos[u] < I.l[u] or pos[u] > I.r[u]: return None
    for u, v in I.E:
        if pos[u] >= pos[v]: return None
    tok = I.L; c = 0; g = 0.0; e = 0.0
    for k, u in enumerate(p):
        c += int(I.pin[u]) * tok + int(I.pout[u]) * int(I.o[u]); tok += int(I.o[u])
        if k: g += I.S[p[k - 1], u]; e += I.R[p[k - 1], u]
    return c, g, e

def score(I, p):
    z = evaluate(I, p)
    if z is None: return 0.0
    c, g, e = z
    if c > I.B: return 0.0
    return 100 * ((I.Q + g) / I.U) * math.exp(-c / I.B - 0.002 * e)

def links(p):
    return set(zip(p[:-1], p[1:]))

def overlap(p, q):
    a = links(p); b = links(q)
    return len(a & b) / max(1, len(a))

def reverse_instance(path, outpath):
    """Write the reversed instance: order reversed <-> same objective.
    o'=pin, pin'=o, S'=S^T, R'=R^T, edges reversed, windows mirrored. Constant part matched by L0'/pout', B' = B - residual."""
    I = load(path); n = I.n
    C0 = I.L * int(I.pin.sum()) + int((I.pout * I.o).sum())
    so = int(I.o.sum())
    L2 = C0 // so if so > 0 else 0
    res = C0 - L2 * so
    pout2 = [0] * n
    # o' = pin; constant' = L2*sum(pin')... careful: T'_k = L0' + sum o' earlier; constant part = L0'*sum(pin') + sum pout'*o'
    # pin' = o, o' = pin -> constant' = L2*sum(o) + sum pout2*pin
    j = int(np.argmin(I.pin)); pout2[j] = res // int(I.pin[j]); rem = res - pout2[j] * int(I.pin[j])
    B2 = I.B - rem
    t = I.tok; it = 3
    lines = [f"{n} {L2} {B2}"]
    for i in range(n):
        lines.append(f"{t[3+4*i]} {I.pin[i]} {I.o[i]} {pout2[i]}")
    base = 3 + 4 * n
    St = [t[base + k] for k in range(n * n)]
    Rt = [t[base + n * n + k] for k in range(n * n)]
    for a in range(n): lines.append(' '.join(St[b * n + a] for b in range(n)))
    for a in range(n): lines.append(' '.join(Rt[b * n + a] for b in range(n)))
    lines.append(str(len(I.E)))
    for u, v in I.E: lines.append(f"{v+1} {u+1}")
    for i in range(n): lines.append(f"{n - I.r[i]} {n - I.l[i]}")
    open(outpath, 'w').write('\n'.join(lines) + '\n')
    return rem

if __name__ == '__main__':
    cmd = sys.argv[1]
    if cmd == 'rev':
        print(reverse_instance(sys.argv[2], sys.argv[3]))
    elif cmd == 'unrev':
        p = read_order(sys.argv[2]); p.reverse()
        open(sys.argv[3], 'w').write(' '.join(str(x + 1) for x in p) + '\n')
    elif cmd == 'score':
        I = load(sys.argv[2])
        for f in sys.argv[3:]: print(f, '%.4f' % score(I, read_order(f)))
