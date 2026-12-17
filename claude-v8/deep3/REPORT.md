# deep3/ — rollout (pilot) ranking inside the release beam (17 Dec 2026)

Base: basin/big.cpp (T17 release beam, BIGSEC/BIGW caps). Judge-equivalent run = ROUTE_SECONDS=1.85 BIGW=12000 BIGSEC=4.5.
Tools: mk.py + patches.py (named patches on basin/big.cpp), comp.sh (2x-time completion of a dumped state on the suffix
instance, deep2/cmpl/bigc, FSPAR=1 for sparse), rwc.sh (fixed-width-W completion, bin/rw = bigc + env RW), sel.py, cor.py.

## 1. Greedy rollout vs expensive completion (patch dumproll, bin/dr; RCK = checkpoint depth fraction)
Greedy rollout = width-1 continuation with the beam's own candidate generator, key, lookahead (fbFull at the checkpoint,
fbUpd per step), deadline check; value = true linearised objective (unsteered W0 links - cost/B). Cost per rolled state:
0.57 ms (sparse n 450 from depth 200), 0.31 ms (dense f12 n 390 from depth 175) = about 1/3 of what the main beam spends
per state over the same levels.
50 states per instance (top 20 by key, top 15 by rollout, 15 random), each completed twice by a 2x-time release beam (comp.sh).
| inst | depth | W | completion spread | state sd (seed noise) | corr(key, compl) | corr(greedy rollout, compl) | corr(key, rollout) all W |
|---|---|---|---|---|---|---|---|
| gs10a (sparse) | 200/450 | 808 | 1.59 % | 0.35 % (0.19 %) | +0.08 | +0.23 | +0.04 |
| f12 (dense, tight) | 175/390 | 3745 | 0.78 % | | +0.18 | -0.04 | +0.02 |
Group means (gs10a / f12): top-key 20 34.61 / 31.33, top-rollout 15 34.63 / 31.31, random 15 34.60 / 31.32. Best completion
gs10a 34.90 came from key rank 649 (seed 1) and rank 2 (seed 2-mean); f12 best 31.43 = key rank 1.
Greedy rollouts score far below beam answers (gs10a 29.9-30.9 vs 34.0) and carry ~no ranking information on dense.

## 2. Narrow-beam completions as the predictor (rwc.sh, bin/rw = fixed-width release beam on the suffix instance)
Same 50 states. corr(fixed-width-W completion, 2x completion); top-10-by-rollout mean completion vs all-50 mean:
| inst | W 4 | W 16 | W 64 | W 256 | top10 by W16 vs all |
|---|---|---|---|---|---|
| gs10a | +0.03 | +0.32 | +0.34 | +0.28 | 34.686 vs 34.612 (+0.21 %) |
| f12 | +0.23 | +0.65 | +0.28 | +0.71 | 31.370 vs 31.319 (+0.16 %) |
(f12 suffix runs are wall/tight: the release's lambda probes at width 100 run inside every rollout, so "W 16" there is
partly a width-100 beam.) Signal is real but moderate; f12 state effect sd 0.17 % (seed noise 0.06 %), gs10a 0.32 % (0.19 %).

## 3. In-beam pilot (patch pilot, bin/pl): mini-beam rollouts (width RW, own lookahead rows, dedupe, deadline check) of the
top-RM states by key at depth RCK*n; RKEEP>0 prunes the beam to the RKEEP best-rolled states; the best rollout completion
is also a candidate answer (returned if it beats the beam's final state). Only in beam calls with W >= 1000.
Cost: RM 32 x RW 16 from depth .45n = 0.12 s on f12 (~7 % of the run); from .8n 0.05 s.
Equal-time screens (ROUTE_SECONDS 1.85, 3 paired seeds, % vs base = basin/big.cpp build, se in brackets):
| variant | H (7 dense headroom) | S (gs10a gs23a e10 s10a) |
|---|---|---|
| c1: RCK .45 RM 32 RW 16, candidate only | -0.064 (.031) | |
| k8: RCK .45 RM 32 RW 16 RKEEP 8 | -0.087 (.032) / -0.132 (.081) (subset) | -0.653 (.176) |
| k16w8: RCK .45 RM 64 RW 8 RKEEP 16 | -0.108 (.035) | |
| L60w4: RCK .6 RM 128 RW 4 RKEEP 32 | -0.102 (.051) (4 inst) | -0.562 (.138) |
| L75: RCK .75 RM 64 RW 16 RKEEP 32 | -0.099 (.067) (4 inst) | -0.556 (.180) |
=> Pruning the beam to the best-rolled states is clearly harmful (sparse -0.6 %): the beam's breadth matters more than
the ranking signal of narrow rollouts. DEAD as a pruning rule.
Observation: on f25 (two wall rounds) a width-16 rollout of the top-32 states at depth .8n beat the beam's own final
answer (round 2: +0.0038 in log score) -> test the rollouts as a cheap END-GAME candidate generator (no pruning).
End-game candidates only (no pruning), % vs base, se:
| variant | H screen (seeds 1-3) | S screen (3 seeds) | H confirm (seeds 11-14) | D f01 f04 f14 (11-14) | f08 f21 a09_2 a22_2 |
|---|---|---|---|---|---|
| e80: RCK .8 RM 32 RW 16 | -0.001 (.022) | -0.335 (.213) | | | |
| e90: RCK .9 RM 64 RW 16 | +0.038 (.029) | -0.039 (.231) | +0.005 (.031) | +0.034 (.027) | +0.003/+0.013/+0.002/-0.065 |
| e85w64: RCK .85 RM 16 RW 64 | +0.034 (.027) | -0.106 (.237) | +0.000 (.029) | +0.048 (.023) | +0.003/+0.016/+0.006/-0.007 |
| e9w64: RCK .9 RM 32 RW 64 | | | -0.048 (.033) | +0.050 (.037) | +0.003/+0.009/+0.155/-0.017 |
=> End-game rollouts are noise (the f25 win was a one-off). Sparse cells move +-0.3-0.6 % per copy with 3 seeds: sparse
cannot be resolved below ~0.2 % without ~30+ seeds per copy. DEAD.

## 4. Better key from cheap features (patch featdump, bin/fd; reg.py)
Every state of the main beam at depth .3/.5/.7 n (f12 f25 mt03 gs10a; ROUTE_SECONDS 30 BIGSEC 1.6 = judge-like width), with a
width-32 in-beam rollout of ~250 random states as the target (12 dumps, 33k states, ~2.9k rollouts).
corr(key, rollout) per dump: -0.09 .. +0.18 (median +0.05). Single features (val, cost, Hin, Hout, minRank, holes, hole lag)
|corr| <= 0.35 with signs flipping between instances/depths. 2-fold-CV linear refit on (val, cost, Hin, Hout): <= 0.12 on
8 of 12 dumps, 0.27-0.34 on f12 .7, gs10a .5/.7; all 8 features: same. Refit weights are unstable (cost weight -5.9 .. +1.1)
except a weak common tilt: Hin weight > 1 (7/12) and Hout weight < 1 (6/12) relative to the beam's equal split.
=> no stable key correction exists in these features; only the in/out lookahead split is worth an end-to-end check (patch hsplit).
End-to-end check of the split (bin/hs, env HA/HB scale incoming/outgoing lookahead), 3 paired seeds, % vs base:
| HA/HB | H (7) | D (f01 f14) | S (gs10a gs23a) |
|---|---|---|---|
| 1.0/0.6 | -0.027 (.035) | +0.010 (.022) | -0.142 (.246) |
| 1.3/0.7 | -0.005 (.027) | +0.047 (.013) | -0.341 (.384) |
| 1.5/0.5 | -0.032 (.028) | +0.029 (.038) | -0.757 (.128) |
| 1.5/1.0 | -0.068 (.030) | -0.041 (.024) | -0.267 (.203) |
=> the equal in/out lookahead weight is right; DEAD.

## Verdict (17 Dec)
Nothing wins. Rollout information is real but weak (narrow-beam completions correlate +0.3 sparse / +0.3-0.7 dense with
2x completions; greedy rollouts ~0) and every way of using it inside the judge budget is neutral or negative:
pruning to best-rolled states -0.09..-0.13 % dense, -0.56..-0.65 % sparse; end-game rollout candidates +0.00..+0.05 % (noise);
key refits from cheap features unstable (CV corr <= 0.12 on 8/12 dumps); split in/out lookahead weights -0.03..-0.07 % dense.
Why: completion quality at mid depth is decided by the suffix search, not by which mid-depth state is kept (random beam
states from key rank ~650 complete as well as the top-20 keys); the beam's breadth is what produces the good suffix, so any
rollout spend or narrowing costs more than the ranking signal returns. Peak memory of the pilot build = base (78.7 vs 78.1 MB on f12).
Files: patches.py (dumproll, pilot, featdump, hsplit), src/*.cpp, ev1-ev5.txt (raw), out/dr_*, out/c_*, out/rw_*, out/fd_*.
