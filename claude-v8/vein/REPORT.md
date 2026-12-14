# vein: deep dive into the weak tests (sparse t10/t23, clustered t06/t19) — 13 Dec 2026, session b9223c85
Tools: vein/links.py (weak-link census), vein/risk.py (R vs S structure), vein/dec.py (score decomposition), seeds.txt.
1. Chaining is NOT the sparse problem: t10 champion uses 5 links with S<50 (only 9 % of pairs have S>=50); 97 links S<80.
2. R is uniform [0,1] independent of S at every strength level (all families). Risk price c = .002(Q+G) = 78 S-units (t10), 124 (t06).
   => "excellent" successors (S>=90, R<=.2) ~2 per agent on sparse; champion link value w = S-cR averages the ~4th-5th best out-option per agent (same rank as dense).
3. THE weak term is COST REGRET (C - C_smith)/B: dense t01 1.7 %, sparse t10 5.5-5.75 %, t23 5.5 %, clustered t06 3.5 %, t19 4.3 %.
   With few strong partners, following them forces long Smith-rank jumps (Thm 2 displacement law); this is where sparse/clustered lose 3-4 % more than dense.
4. Seed spread at clock 2.55 (6 seeds, loaded Mac): t10 37.64-38.07 (1.1 %), t06 40.61-40.77 (0.4 %). Same seed varies with machine load (t10 s1: 37.41 / 37.94 / 37.68).
   Seeds trade regret against E at equal totals (t10: regret .053-.056, .002E .157-.166).
5. 4x clock (10.2) on the loaded Mac did NOT beat 2.55 (t10 37.52, t06 40.38): local compute-scaling numbers on these tests are inside the load noise; only paired, unloaded runs count.
NEEDS (independent view):
 (a) Sparse/clustered: the beam's prefix ranking must price Smith-rank jumps better (regret 5.5 % vs 1.7 % dense). A proven per-arc lower bound on that price is available (Thm 10 charges: direct inversion + between-rank min-charge) -> candidate: add the Thm-10 arc charge to the beam's link value on sparse/clustered only, kill-test paired seeds on lps12 + clustered set.
 (b) Speed on sparse (judge 2.5-3.4x slower, 116 MB): per-state lookahead arrays dominate memory traffic -> other session's fast/ work.
 (c) Measurement: local runs on a shared Mac are too noisy for <1 % effects on sparse; use ROUTE_CLOCK work-based budget or pinned width for A/B.

## Test (a): Thm-10 arc charge inside the beam (input transform vein/chg.cpp, A/B vein/ab.sh, ab_lps12.txt) — NULL
lps12, 12 sparse instances x 2 seeds, paired, scored on the original instance:
- kappa .25: -0.025 % (se .097, 14/24 wins)
- kappa .5: -0.002 % (se .122, 13/24 wins)
- kappa 1: -0.030 % (se .120, 11/24 wins)
The charge DOES move the solution mix: s10c regret .057 -> .050, but E 71 -> 80, and totals stay equal.
=> The sparse family sits on a FLAT FRONTIER. Very different orders (regret .047-.057, .002E .143-.162, G/link 81-83) tie within ~1 %.
The weak tests' deficit is variance across near-equal optima plus compute starvation, not a mispriced term in the beam.
Gains there come only from more effective width (speed/memory), not from re-weighting.
