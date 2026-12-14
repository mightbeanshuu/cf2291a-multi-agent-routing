# treediff agent log (12 Dec 2026) — Euler-tour / tree-diff beam: cost model first, verdict NO-GO (stopped before the build)

## Measurement (prof.py = c5 + per-phase timers; -DXUPD=2 runs 2 extra fbUpd per kept child on an L1-resident scratch G)
c5 at FIXW 3000, local (Apple Silicon), ns per kept state:
| test | auction+fbFull | gen | select/dedup | child build | of which fbUpd | total | own-slot | memcpy B per non-own child |
|---|---|---|---|---|---|---|---|---|
| t01 | 59 | 218 | 111 | 227 | 107 | 615 | 60 % | 366 |
| t03 | 62 | 234 | 94 | 247 | 103 | 651 | 53 % | 530 |
| t10 | 212 | 367 | 146 | 294 | 116 | 1057 | 57 % | 667 |
| t14 | 59 | 240 | 128 | 239 | 112 | 681 | 58 % | 411 |
| t18 | 59 | 209 | 82 | 264 | 99 | 624 | 57 % | 491 |
Marginal fbUpd = 99-116 ns even with G in L1 -> the incremental-H update is ALU/latency bound (watch lists, fbNx rescans, bit tests), not memory bound.

## Cost model for tree-diff (per leaf per layer, local ns), using the compact agent's 3.5 tree edges per leaf at W=3000
- updates: 3.5 x apply (fbUpd ~105 + Fenwick cost/hash/bits/minRank/undo-log ~25) + 3.5 x undo (log restore + Fenwick ~30) = ~560
- gen ~0.9 x c5 (G in L1, candidates below a running top-W2e threshold not stored), select ~0.4 x c5, auction/full only at the base ~5, computeD + tour rebuild ~30
- t01: ~835 vs c5 615 -> 1.36x MORE local work. Judge: c5 runs at 1.71x local (C1), a pure-ALU tree-diff at ~1.41-1.5x -> ~1180-1250 vs 1052 ns: tree-diff ~12-19 % SLOWER on the judge.
- Optimistic variant (per-agent cached watch pointers in the mutable state so a watcher update is O(1), apply ~70 ns, undo ~20): ~590 local, ~830-885 judge -> at most 1.19-1.26x faster, and only if fbUpd can really be halved (unproven).
  Expected official value of that best case ~+0.5 pts (1.9 pts per 2x), with a realistic case of a loss.
- Root cause: c5 does ONE lookahead update per kept child; tree-diff does 3.5 apply + 3.5 undo per leaf, and the update is the expensive ALU part. Memory headroom of C1 on the judge is only 1.71/1.41 = 1.21x, smaller than the extra ALU.

## Decision
Stopped before writing the tree-diff beam (coordinator's rule: build only if a clear judge margin). No probe or release built.
