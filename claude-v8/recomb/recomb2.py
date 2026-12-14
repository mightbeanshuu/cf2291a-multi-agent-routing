# recomb2.py INSTANCE OUT1 OUT2 ... : exact recombination where splices need only EQUAL PREFIX SETS
# (last agents may differ: the junction link is re-scored). Positions are preserved, so windows and precedence stay valid,
# and the cost of every suffix agent depends only on the prefix set.
import sys, math, random
sys.path.insert(0, __file__.rsplit('/', 1)[0])
from recomb import load, score
def main():
    inst = sys.argv[1]; outs = sys.argv[2:]
    n, L0, B, Q, O, pin, pout, S, R = load(inst)
    sols = [[int(x)-1 for x in open(f).read().split()] for f in outs]
    uniq = []
    for s in sols:
        if s not in uniq: uniq.append(s)
    sols = uniq; K = len(sols)
    sc = [score(s, n, L0, B, Q, O, pin, pout, S, R) for s in sols]
    best = max(range(K), key=lambda i: sc[i][0]); D = sum(Q) + sc[best][1]
    rnd = random.Random(7); hv = [rnd.getrandbits(64) for _ in range(n)]
    M = (1 << 64) - 1
    H = [[0]*(n+1) for _ in range(K)]; TT = [[L0]*(n+1) for _ in range(K)]
    for i, s in enumerate(sols):
        for k in range(n): H[i][k+1] = (H[i][k] + hv[s[k]]) & M; TT[i][k+1] = TT[i][k] + O[s[k]]
    # dp[k]: dict (setHash,last) -> (value, backkey)
    dp = [dict() for _ in range(n+1)]
    for i, s in enumerate(sols):
        key = (H[i][1], s[0]); v = -pin[s[0]]*L0/B
        if key not in dp[1] or v > dp[1][key][0]: dp[1][key] = (v, None)
    splices = 0
    for k in range(1, n):
        groups = {}
        for i in range(K): groups.setdefault(H[i][k], []).append(i)
        for (h, last), (v, _) in dp[k].items():
            for j in groups.get(h, []):
                x = sols[j][k]
                nv = v + S[last][x]/D - 0.002*R[last][x] - pin[x]*TT[j][k]/B
                key = (H[j][k+1], x)
                if key not in dp[k+1] or nv > dp[k+1][key][0]: dp[k+1][key] = (nv, (h, last))
        if any(len(g) > 1 for g in groups.values()): splices += 1
    key = max(dp[n], key=lambda z: dp[n][z][0]); order = []
    for k in range(n, 0, -1):
        order.append(key[1]); key = dp[k][key][1]
    order.reverse(); assert sorted(order) == list(range(n))
    rs = score(order, n, L0, B, Q, O, pin, pout, S, R)
    print(f"{inst.split('/')[-1]} distinct {K} best {sc[best][0]:.4f} recomb {rs[0]:.4f} gain {100*(rs[0]/sc[best][0]-1):+.3f}% positions_with_shared_sets {splices}/{n-1}")
    if len(sys.argv) > 2 and '-w' in sys.argv[0]: pass
    return order
if __name__ == '__main__': main()
