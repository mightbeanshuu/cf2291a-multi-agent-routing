# Wide/sparse beam (wide agent, 12 Dec) — verdict: NEGATIVE, the width route is closed

## 1. Diagnostics (w0diag.cpp = v14a1 + ROUTE_DIAG=1; round 0 = main round)
| test | family | We avg (cap 12000) | cand/state | cand/s | gen / sel s | distinct sets | max states per last |
|---|---|---|---|---|---|---|---|
| t10 | sparse, n 450, 1 round | 7568 | 104.5 | 94M | 2.16 / 1.57 | 98.0 % | 293 |
| t23 | sparse | 6976 | 100.7 | 84M | 2.14 / 1.59 | 97.2 % | 377 |
| t15 | dense, 2 rounds | 5530 / 4741 | 82 | 96M / 79M | 0.89+1.15 / 1.08+0.92 | 97 % | 285-308 |
| t06 | clustered (path) | 7866 | 75.7 | 70M | 1.95 / 1.82 | 93.2 % | 623 |
| t19 | clustered, n 270 | 12000 (capped) | 69.2 | 85M | 1.31 / 1.30 | 83.9 % | 2466 |
- Throughput ~1.1 us per kept state (~0.95M states/s). 97-98 % of the states are distinct placed sets -> set bucketing is not needed.
- Moves on the final best path (wide round): 93-98 % are in the top-8 steered successors of last, 100 % are in top-16 + first-8 frontier + urgent.
  Smith frontier position is wide: 35-45 % of moves are at 16+ unplaced ranks past the frontier.
- Without H lookahead (SPHT=0), t10 runs at full width (We 11618, 196M cand/s) but scores 37.34 vs 37.94 (-1.6 %). H is essential.

## 2. Sparse expansion (w1.cpp, ROUTE_SPX=1: top-16 successors + 8 frontier + urgent r-k<=4; exact regret via byte-table placed-prefix sums)
- cand/state 105 -> 19, BUT width only 7.6k -> 8.8k (+16 %); without auction 8.4k -> 10.2k (+21 %).
  Bottleneck = per-state H aux (xB 2n bytes + xF n floats ~2.7 KB): random access into it per candidate, memcpy per child, and fullAux recompute
  of every state each 8 layers (auction). Candidate count is not what limits throughput.
- Equal-time A/B, seed 1 (res_spx.txt): mirror7 -0.04 %, sparse5 -0.05 %, clu1 -0.29 %, total -0.95 pts. DEAD.
## 3. Per-last diversity cap max(3, We/120) (ROUTE_LCAP)
- seed 1 (37 inst): mirror7 +0.01 %, sparse5 +0.18 %, clu1 -0.11 %; seeds 2-3 (sparse5+clu1+4 mirror): sparse5 -0.08 %, clu1 +0.16 %, mirror +0.05 %.
  Pooled: sparse5 +0.05 pts over 24 pairs (~0), clu1 +0.32 over 12 (+0.07 %). Caps 60 / 240 on sparse5 (16 pairs): +0.05 % / -0.01 %. = noise.
- Run-to-run noise of identical configs is ~0.25 pts per family set (baseline A in two runs: 919.45 vs 919.20 mirror7).
## Builds
- releases/v14wa/submission.cpp = v14a1 + per-last cap W/120 (64530 bytes, Windows check 0 errors, valid on all benchmarks/*.in at 1 s, CPU 4.67-4.69 s). Expected = v14a1 +-0.1; not worth an official slot unless a slot is free.
- Sparse expansion not built (negative, and +2.5 KB would need stripping).
