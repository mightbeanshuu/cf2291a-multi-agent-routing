# For the prefixes of a given order: how many agents are eligible next (window open, predecessors placed),
# how many of them lie inside the first 128 unplaced Smith ranks, and which unplaced-rank index was chosen.
import sys, functools, numpy as np
exec(open('/private/tmp/claude-501/s/616620035818/scratchpad/r3/lagr.py').read().split("def main():")[0])
n, L0, B, q, o, pin, pout, S, R, E, l, r = read(sys.argv[1])
order = [int(x) - 1 for x in open(sys.argv[2]).read().split()]
sm = sorted(range(n), key=functools.cmp_to_key(lambda a, b: -1 if o[a] * pin[b] < o[b] * pin[a] else (1 if o[a] * pin[b] > o[b] * pin[a] else a - b)))
rk = np.zeros(n, int)
for t, a in enumerate(sm): rk[a] = t
preds = [[] for _ in range(n)]
for u, v in E: preds[v].append(u)
placed = np.zeros(n, bool); tot = []; inband = []; chosen = []; strongel = []
for k, a in enumerate(order):
    unp = [x for x in sm if not placed[x]]
    idx = {x: i for i, x in enumerate(unp)}
    el = [x for x in unp if l[x] <= k <= r[x] and all(placed[u] for u in preds[x])]
    tot.append(len(el)); inband.append(sum(1 for x in el if idx[x] < 128)); chosen.append(idx[a])
    if k: strongel.append(sum(1 for x in el if S[order[k - 1], x] >= 50))
    placed[a] = True
tot = np.array(tot); inband = np.array(inband); chosen = np.array(chosen); se = np.array(strongel)
h = slice(0, n - 130)
print(f"n={n} eligible next (first n-130 steps): mean {tot[h].mean():.1f} median {np.median(tot[h]):.0f} min {tot[h].min()} | inside first 128 unplaced ranks: mean {inband[h].mean():.1f} | eligible with a strong link from the last agent: mean {se[h].mean():.1f}")
print(f"   chosen unplaced-rank index: mean {chosen.mean():.1f} p90 {np.percentile(chosen,90):.0f} p99 {np.percentile(chosen,99):.0f} max {chosen.max()}")
