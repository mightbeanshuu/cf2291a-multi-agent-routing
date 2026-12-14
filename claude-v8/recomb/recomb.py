# recomb.py INSTANCE OUT1 OUT2 ... : exact partition recombination of several valid orders.
# Two prefixes with the same agent set and the same last agent have identical futures (T depends only on the set),
# so a DP over the union of visited (set,last) states picks the best segment between shared states.
import sys, math, random
def load(f):
    t = open(f).read().split()
    n = int(t[0]); L0 = float(t[1]); B = float(t[2])
    a = [list(map(float, t[3+4*i:7+4*i])) for i in range(n)]
    p = 3+4*n
    S = [list(map(float, t[p+i*n:p+(i+1)*n])) for i in range(n)]; p += n*n
    R = [list(map(float, t[p+i*n:p+(i+1)*n])) for i in range(n)]; p += n*n
    return n, L0, B, [x[0] for x in a], [x[1] for x in a], [x[2] for x in a], [x[3] for x in a], S, R
def score(order, n, L0, B, Q, O, pin, pout, S, R):
    T = L0; C = 0; G = 0; E = 0
    for k, x in enumerate(order):
        C += pin[x]*T + pout[x]*O[x]; T += O[x]
        if k: G += S[order[k-1]][x]; E += R[order[k-1]][x]
    q = sum(Q); U = q + 100*(n-1)
    return 100*(q+G)/U*math.exp(-C/B)*math.exp(-0.002*E), G, E, C
def main():
    inst = sys.argv[1]; outs = sys.argv[2:]
    n, L0, B, Q, O, pin, pout, S, R = load(inst)
    sols = [[int(x)-1 for x in open(f).read().split()] for f in outs]
    sc = [score(s, n, L0, B, Q, O, pin, pout, S, R) for s in sols]
    best = max(range(len(sols)), key=lambda i: sc[i][0])
    D = sum(Q) + sc[best][1]
    rnd = random.Random(1); hv = [rnd.getrandbits(64) for _ in range(n)]
    # DP layer by layer: dict key (hash,last) -> (value, src solution, k) with back pointers
    INF = -1e18
    prev = {}; back = []
    T = {}
    for k in range(n):
        cur = {}
        for i, s in enumerate(sols):
            if k == 0: h = hv[s[0]]; Tk = L0
            else: h = (hi[i] + hv[s[k]]) & ((1 << 64)-1)
            hi_new = h
            x = s[k]
            Tk = L0 + (Ti[i] if k else 0)
            if k == 0: v = -(pin[x]*Tk)/B; pk = None
            else:
                pk = (hi[i], s[k-1]); pv = prev[pk][0]
                v = pv + S[s[k-1]][x]/D - 0.002*R[s[k-1]][x] - pin[x]*Tk/B
            key = (h, x)
            if key not in cur or v > cur[key][0]: cur[key] = (v, pk)
            hs[i] = hi_new
        back.append(cur); prev = cur
        for i, s in enumerate(sols):
            hi[i] = hs[i]; Ti[i] = (Ti[i] if k else 0) + O[s[k]]
    # reconstruct
    key = max(prev, key=lambda z: prev[z][0]); order = []
    for k in range(n-1, -1, -1):
        order.append(key[1]); key = back[k][key][1]
    order.reverse()
    assert sorted(order) == list(range(n))
    rs = score(order, n, L0, B, Q, O, pin, pout, S, R)
    shared = sum(1 for k in range(n) if len(back[k]) < len(sols))
    print(f"{inst.split('/')[-1]} sols {len(sols)} best {sc[best][0]:.4f} mean {sum(x[0] for x in sc)/len(sc):.4f} recomb {rs[0]:.4f} gain {100*(rs[0]/sc[best][0]-1):+.3f}% layers_with_merges {shared}/{n}")
    if len(sys.argv) and '--write' in []: pass
    open('/tmp/recomb_last.out','w').write(' '.join(str(x+1) for x in order)+'\n') if False else None
    return order
hi = []; hs = []; Ti = []
if __name__ == '__main__':
    k = len(sys.argv) - 2
    hi = [0]*k; hs = [0]*k; Ti = [0]*k
    main()
