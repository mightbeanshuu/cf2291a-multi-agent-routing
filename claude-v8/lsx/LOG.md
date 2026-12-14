# lsx — can a lean LS beat the beam at judge-equivalent compute? (12 Dec 2026)

Setup: champion `bin/beam` = releases/v14SC/submission.cpp (clang -O2), run with ROUTE_SECONDS=1.85 (judge-equivalent, judgespeed/).
LS drivers: `bin/ls0` = clu2/rel_d.h (the v14Ca clustered annealer, forced on everything), `bin/lsx` = lsx.h (readable rewrite of
rel_d.h + knobs LX_* + new moves: guided swap (LX_PS) and ejection double-insertion (LX_PE), LX_FIN=1 returns the final state).
All runs LS_SEC=1.85 CPU, start = EDF greedy (drv.cpp), 2 processes at a time, paired by (instance, seed) and run concurrently.
Scripts: run.py (paired runner -> res.txt, outputs deleted), pair.py A B (per-family paired %), q.sh (quick sums), anat.py (anatomy).

## 1. Baseline at 1.85 s (mirror7, seed 1): ls0 vs beam
dense -1.14 % (0/6), windowed -1.50 % (0/6), precedence -0.73 % (0/6), sparse -2.44 % (0/2), lowsyn t13 -4.39 %, small -2.2 % (t07 -4.3),
clustered +0.11 % (beam binary already runs this LS there). Per test: only t19 +0.26 (clustered), t20/t24 tie (both exact).

## 2. Throughput (lsxc = counting build, 1.85 s, machine shared with one other solver)
t01 (n 275, dense): 10.4 M moves = 6.1 M moves/s, 330 M exact insertion evaluations = ~195 M evals/s (avg 45 positions scanned per heat-bath move);
t03 (windowed): 15.5 M moves, 209 M evals (windows cut scans to ~19); t06 (clustered): 8.5 M moves, 321 M evals.
Acceptance: heat-bath 1-3 %, guided 0.2-0.4 %. Every delta is exact O(1) (links: 3 or 4 matrix reads; cost: prefix sums of O and pin:
rotation dC = (PO[c]-PO[b])(PP[b]-PP[a]) - (PO[b]-PO[a])(PP[c]-PP[b]); swap dC = pin_a*O_M - O_a*P_M + O_b*P_M - pin_b*O_M + pin_a*O_b - pin_b*O_a).
=> "a 6 MB solver must do many millions of exact evaluations": ours already does ~2e8/s. Throughput is not the gap.

## 3. Knobs at 1.85 s, dense/windowed/precedence dev set (t01 t02 t03 t04 t14 t15 t17 t18, seed 1; beam 316.26 / 316.44)
base 311.16; T1 3: 310.73; T0 8: 310.98; T0 25: 310.99; cost x0.8: 311.35; cost x1.3: 312.29; +guided swaps .2: 311.44; +ejection .2: 311.36.
All within ~+-0.35 % of each other, ~-1.3..-1.6 % below the beam.

## 4. Hybrids beam -> LS at 1.85 s total (dev set)
- beam 1.5 s + LS polish 0.35 s (T0 1..6): 316.086 -> 316.10 (+0.005 %) vs beam 1.85 s 316.44. DEAD.
- beam 0.3 s (311.68) + LS 1.55 s: 312.19. beam 0.8 s (315.70) + LS 1.05 s: 315.76. The beam's time is worth far more than LS time.

## 5. What drives the gap (melt test, LX_FIN=1 = final state, T1 = 1)
Start from the 1.85 s beam order (316.44) and anneal 1.85 s:
  T0 15 (the LS's normal start temperature): final 311.99 (= LS from scratch, 311.18); T0 8: 315.61; T0 4: 316.33.
From greedy: T0 15: 311.18, T0 8: 311.03, T0 4: 307.99.
=> At every temperature where the LS can move (T >= ~8 S-points), it leaves the beam basin and refreezes ~1.5 % lower; at temperatures cold
enough to keep beam-quality states (T <= 4) it cannot travel from a greedy start. The good states are an entropically tiny, isolated set
(golf-hole landscape for iid link values + Smith-order cost). The beam reaches them by systematic prefix search with the lookahead; no
local move set we have makes them reachable downhill. Anatomy (anat.py) on t01/t03: LS is worse on BOTH links (W/link 84.0 vs 84.8; 74.8 vs 76.9)
and regret (.0254 vs .0227 B; .0184 vs .0152 B); 20 s LS still below the 1.85 s beam (t01 48.48 vs 48.79, t03 35.26 vs 35.61).

## 6. Clustered LS knobs at 1.85 s (cdev = c06_1,2 g06_1,2 g19_1,2 t06 t19; base 316.73)
T0 10/22: 316.16/316.17; T1 4/8: 316.84/316.54; DM 80/160: 316.59/317.09; PG .2/.4: 316.40/316.86; PM .15/.45: 316.88/317.23;
swaps .15: 316.96; ejection .15: 317.21; cost x1.3/x0.8: 316.77/315.79; K 6/12: 316.94/316.83. All within noise (+-0.15 %).
The 4.75 s-tuned clustered annealer is already right at 1.85 s.

## 7. Full paired comparison, 2 seeds, mirror7 + fam/inst (36 fresh clustered/sparse)
(a) ROUTE_SECONDS=1.85 for the beam (res_sec185.txt):
  ls0 vs beam: clustered +0.004 % (se .034, 25/44), dense -1.10 % (0/12), windowed -1.33 % (0/12), precedence -0.73 % (0/12),
  sparse -3.07 % (0/36), lowsyn -4.36 %, small -2.15 %.  lsxb (cost x1.3 + ejection .15) vs beam: clustered -0.05 %, dense -1.11 % (0/22),
  windowed -1.21 % (0/20), precedence -0.72 % (0/20), sparse -2.65 % (0/36). lsxb vs ls0: sparse +0.43 % (24/36), others noise.
(b) CALIBRATED clock (coordinator's correction: limit 4.75, elapsed x ROUTE_CLOCK=2.55 on both sides, so fixed margins are scaled too;
  beam = bin/beamclk built from beamclk.cpp = v14SC with `CLK*` in the elapsed lambda; LS drivers el = CLK*cpu, LS_SEC 4.75) (res.txt):
  ls0C vs beamC: clustered +0.024 % (se .050, 24/44), dense -1.09 % (0/12), windowed -1.24 % (0/12), precedence -0.83 % (0/12),
  sparse -3.21 % (0/36), lowsyn -4.30 %, small -2.16 %.
  lsxbC vs beamC: clustered -0.022 % (20/44), dense -1.01 % (0/12), windowed -1.17 % (0/12), precedence -0.81 % (0/12),
  sparse -2.88 % (0/36), lowsyn -3.89 %, small -2.16 %.
  Calibration changes nothing qualitatively (beam t01: 48.84 clock-scaled vs 48.79 with ROUTE_SECONDS=1.85).
=> No family where an LS beats the beam by > +0.3 %. On clustered the beam binary already runs this LS (tie by construction). NO RELEASE.
  + benchmarks/tune (26 more dense/windowed/precedence instances, a* mirror7 / b* mirror8, seed 1, calibrated clock): lsxbC vs beamC -1.05 % (se .09, 0/26 wins).
  Combined calibrated: dense -1.05 % (0/22), windowed -1.15 % (0/20), precedence -0.85 % (0/20), sparse -2.88 % (0/36), clustered -0.02 % (20/44).

## Verdict
A lean LS does not beat the beam at the judge's compute on any family. The gap is not throughput (2e8 exact evals/s) or move-delta
cost (all O(1) exact) or tuning (every knob within +-0.35 %), and not the start (beam start + LS polish +0.005 %). It is the landscape:
LS dynamics at movable temperatures lose the beam basin (melt test, section 5). The leaders' low memory is consistent with a compact
parent-pointer beam (W~1000 x n x 16 B ~ 7 MB) as well as with LS; our measurements make "pure LS" the less likely of the two.
Files: lsx.h, drv.cpp (lsx driver, LX_* knobs, ROUTE_CLOCK), drv0.cpp (rel_d driver), beamclk.cpp (v14SC + ROUTE_CLOCK), run.py, pair.py, q.sh, anat.py,
res_sec185.txt (ROUTE_SECONDS runs), res.txt (calibrated runs). No release produced.
