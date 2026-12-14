# expand contracted solution + repair to feasibility. usage: expand.py INST.in MAP SOL_contracted OUT
import sys
inst, mp, sol, out = sys.argv[1:5]
tok = open(inst).read().split(); n = int(tok[0])
# parse windows/edges at end: skip header
p = 3 + 4 * n + 2 * n * n; m = int(tok[p]); p += 1
E = [(int(tok[p + 2 * i]) - 1, int(tok[p + 2 * i + 1]) - 1) for i in range(m)]; p += 2 * m
wl = [int(tok[p + 2 * i]) for i in range(n)]; wr = [int(tok[p + 2 * i + 1]) for i in range(n)]
pred = [[] for _ in range(n)]; succ = [[] for _ in range(n)]
for u, v in E: pred[v].append(u); succ[u].append(v)
# adjusted windows
import collections
indeg = [len(pred[i]) for i in range(n)]; top = [i for i in range(n) if not indeg[i]]
for u in top:
    for v in succ[u]:
        indeg[v] -= 1
        if not indeg[v]: top.append(v)
for u in top:
    for v in succ[u]: wl[v] = max(wl[v], wl[u] + 1)
for u in reversed(top):
    for v in succ[u]: wr[u] = min(wr[u], wr[v] - 1)
frag = [list(map(int, l.split())) for l in open(mp).read().strip().split("\n")]
cs = [int(v) - 1 for v in open(sol).read().split()]
order = [u for f in cs for u in frag[f]]
def feas(a):
    ps = {u: k + 1 for k, u in enumerate(a)}
    return all(wl[u] <= ps[u] <= wr[u] and all(ps[q] < ps[u] for q in pred[u]) for u in range(n))
open(out + ".raw", "w").write(" ".join(str(u + 1) for u in order) + "\n")
rep = 0
def minmove(a):
    a = a[:]
    for it in range(20 * n):
        ps = {u: k + 1 for k, u in enumerate(a)}
        bad = [u for u in range(n) if not (wl[u] <= ps[u] <= wr[u])]
        if not bad: break
        u = max(bad, key=lambda u: max(ps[u] - wr[u], wl[u] - ps[u]))
        k = ps[u]; tgt = wr[u] if k > wr[u] else wl[u]
        a.pop(k - 1); a.insert(tgt - 1, u)
    return a
if not feas(order):
    o2 = minmove(order)
    if feas(o2): order = o2; rep = 2
if not feas(order):
    rep = 1
    key = {u: k for k, u in enumerate(order)}; np_ = [len(pred[i]) for i in range(n)]; placed = [0] * n; res = []
    dord = sorted(range(n), key=lambda u: wr[u])
    for P in range(1, n + 1):
        av = [u for u in range(n) if not placed[u] and np_[u] == 0 and wl[u] <= P]
        av.sort(key=lambda u: key[u]); pick = None
        e = av[0]; cnt = 0; ok = True
        for u in dord:
            if placed[u] or u == e: continue
            sl = wr[u] - P
            if sl > 80: break
            cnt += 1
            if cnt > sl: ok = False; break
        pick = e if ok else min(av, key=lambda u: wr[u])
        placed[pick] = 1; res.append(pick)
        for s in succ[pick]: np_[s] -= 1
    order = res
open(out, "w").write(" ".join(str(u + 1) for u in order) + "\n")
print(f"repaired={rep} feasible={feas(order)}", file=sys.stderr)
