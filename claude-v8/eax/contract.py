# Fragment contraction: fix links present in >= THR fraction of parents, write contracted instance + map.
# usage: contract.py INST.in OUT_PREFIX THR REF.out P1.out P2.out ...
#   -> OUT_PREFIX.in (contracted instance), OUT_PREFIX.map (fragment member lists, 0-based, one per line)
import sys
inst, pre, thr, ref = sys.argv[1], sys.argv[2], float(sys.argv[3]), sys.argv[4]
pars = sys.argv[5:]
tok = open(inst).read().split(); p = 0
def nx():
    global p; p += 1; return tok[p - 1]
n = int(nx()); L = int(nx()); B = int(nx())
q, o, pin, pout = [], [], [], []
for i in range(n):
    q.append(float(nx())); o.append(int(nx())); pin.append(int(nx())); pout.append(int(nx()))
St = [[nx() for j in range(n)] for i in range(n)]
Rt = [[nx() for j in range(n)] for i in range(n)]
S = [[float(v) for v in r] for r in St]
m = int(nx()); E = [(int(nx()) - 1, int(nx()) - 1) for _ in range(m)]
wl, wr = [], []
for i in range(n):
    wl.append(int(nx())); wr.append(int(nx()))
P = [[int(v) - 1 for v in open(f).read().split()] for f in pars]
cnt = {}
for a in P:
    for u, v in zip(a, a[1:]): cnt[(u, v)] = cnt.get((u, v), 0) + 1
A = [int(v) - 1 for v in open(ref).read().split()]
fixed = set((u, v) for (u, v), c in cnt.items() if c >= thr * len(P))
# fragments must be consistent paths (links taken from the reference order only, so they always are)
frag = []; cur = [A[0]]
for u, v in zip(A, A[1:]):
    if (u, v) in fixed: cur.append(v)
    else: frag.append(cur); cur = [v]
frag.append(cur)
nf = len(frag); fid = [0] * n
for i, f in enumerate(frag):
    for u in f: fid[u] = i
# start positions in reference (1-based) and contracted index
posA = {}; k = 1
for i, f in enumerate(frag): posA[i] = k; k += len(f)
lines = [f"{nf} {L} {B}"]
for i, f in enumerate(frag):
    oF = sum(o[u] for u in f); pF = sum(pin[u] for u in f)
    const = 0; T = 0
    for u in f: const += pin[u] * T + pout[u] * o[u]; T += o[u]
    poF = round(const / oF)
    qF = sum(q[u] for u in f) + sum(S[a][b] for a, b in zip(f, f[1:]))
    lines.append(f"{qF:.6f} {oF} {pF} {poF}")
for i in range(nf):
    lines.append(" ".join(St[frag[i][-1]][frag[j][0]] if i != j else "0" for j in range(nf)))
for i in range(nf):
    lines.append(" ".join(Rt[frag[i][-1]][frag[j][0]] if i != j else "0" for j in range(nf)))
fe = sorted(set((fid[u], fid[v]) for u, v in E if fid[u] != fid[v]))
lines.append(str(len(fe)))
for u, v in fe: lines.append(f"{u+1} {v+1}")
for i, f in enumerate(frag):
    lo = max(wl[u] - t for t, u in enumerate(f)); hi = min(wr[u] - t for t, u in enumerate(f))
    off = posA[i] - (i + 1)
    l2 = max(1, lo - off); r2 = min(nf, hi - off)
    if l2 > i + 1: l2 = i + 1
    if r2 < i + 1: r2 = i + 1
    lines.append(f"{l2} {r2}")
open(pre + ".in", "w").write("\n".join(lines) + "\n")
open(pre + ".map", "w").write("\n".join(" ".join(map(str, f)) for f in frag) + "\n")
print(f"n={n} fixedLinks={len(fixed)} used={n-nf} fragments={nf} maxfrag={max(len(f) for f in frag)}", file=sys.stderr)
