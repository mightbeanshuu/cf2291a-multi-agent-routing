# Gold-mine hunt (gold agent, 12 Dec) — work in progress, numbers filled in as runs finish
Tools: claude-v8/gold/run1.sh (job runner), tab.py (per-test table), decomp.cpp (score decomposition + valid linearised bound),
v14a1ts.cpp (= v14a1 with beam time/width caps scaled by ROUTE_SECONDS/4.75; ROUTE_TS0=1 keeps caps = long annealer after the beam).

## Measured so far
1. Official variance ceiling (results/official-ab-dec11/pertest.txt, 15 same-level runs): sum over tests of (best run - v14a1 3-run mean) = +1.24.
   Local pool (bat2 poolstat, 10 configs): best-of-10 minus mean = +1.41 mirror7 / +1.55 sparse5 / +0.58 clu1.
   => even a perfect oracle portfolio is worth ~1.2 pts; a real one (time split) is worth less. Not a mine.
2. Official v14a1 (3 runs) vs v14s3+v14s4 (4 runs), per test: only #10 is significant (+0.243, se .107); #23 +0.10 (se .10); #6 -0.11 (se .08);
   #14 -0.075 (se .04). Total +0.34.
3. Time sensitivity, mirror7, 2 seeds (v14a1ts, beam time AND width cap scaled): 9.5 s vs 4.75 s = +0.36 (+0.04 %).
   Full table (claude-v8/gold/tab_time.txt), mirror7, 2 seeds per cell, % vs 4.75 s:
   | test | 9.5 s | 19 s | family |
   |---|---|---|---|
   | t10 | 0.00 | +0.86 | sparse (both seeds: 37.75/37.84 -> 38.06/38.18) |
   | t23 | +0.07 | +0.56 | sparse |
   | t06 | +0.17 | +0.43 | clustered |
   | t17 | +0.17 | +0.26 | windowed m=0 |
   | t18 | +0.12 | +0.23 | precedence m=4n |
   | t01/t02 | +0.01/+0.02 | +0.17/+0.18 | dense |
   | t15 | +0.16 | +0.13 | dense |
   | t22/t04 | +0.11/+0.08 | +0.12/+0.11 | windowed |
   | t19 | +0.03 | +0.10 | clustered |
   | t07 t09 t12 t16 t20 t21 t24 t25 t03 t08 | 0 | 0 (+-0.02) | saturated |
   Sum: 9.5 s +0.36 (+0.04 %), 19 s +1.29 (+0.14 %). => a 4x faster beam is worth ~+1.3 local points, 2x only +0.36;
   nothing is close to the leaders' +7 by compute. 10 tests are flat even at 4x (saturated for this formulation).
4. Long annealer after the beam (v14a1ts ROUTE_TS0=1 at 19 s: beam unchanged at 4.3 s, annealer gets ~14.5 s), mirror7 seed 1 (res_sa.txt):
   -0.02 % vs the 4.75 s runs, zero on every test incl. sparse t10 (37.68). => the 4x gains above are BEAM WIDTH, not annealing.
5. Warm-start SA (claude-v8/fsa, 30 s, ~0.9e9 proposals per run, T 3->.05 and 8->.1 S-points, W 60) from v14a1 outputs on t01 t15 t10 t23 t06 t19 t04 t17:
   0 improvement on 16 of 16 runs (res_fsa.txt). The beam orders are deep local optima for or-opt/swap/insert even with reheating.

## PRIORITY ITEM (main session): does v14a1's #10 gain generalize to FRESH seeds?  -> YES on the sparse family
Fresh instances made with the exact mirror7 recipes (claude-v8/gold/gen_fresh.sh; new base agents + new S/R + new windows/budget):
- s10_1..8: mirror7 t10 recipe = gen_sparse_r (n 450) -> gen_m4 (m 0, slack 1.60, wf .21, hw .1, noise .02) -> gen_sr (rmax 1, p90 .02, p50 .09, lowmax .5).
- g06_1..6: mirror7 t06 recipe = fresh ordinary agents (base_ord.py) -> gen_geo (.2 20 15 2D 20 clusters .06) -> gen_m4 (slack 1.46, wf .21).
- c06_1..6: the newer clustered model (gen_clu.py, K 11, lowmax 30) on the g06 seeds.
v14a1 vs v14s4, 4.75 s, solver seeds 1 and 2, both binaries run concurrently on the same instance (res_fresh.txt, pair.py):
| family | pairs | v14a1 vs v14s4 | se | wins | per instance (mean of 2 seeds) |
|---|---|---|---|---|---|
| sparse s10 | 16 | **+0.240 %** | .072 | 12/16 | +.12 +.21 -.09 +.36 +.47 +.61 +.16 +.08 (7 of 8 positive) |
| clustered clu-model c06 | 12 | +0.130 % | .090 | 8/12 | +.29 +.23 +.09 -.35 +.38 +.13 |
| clustered geo g06 | 12 | +0.067 % | .044 | 8/12 | -.05 +.13 +.21 .00 +.17 -.05 |
=> The steering gain on the sparse family is real on fresh seeds (3.3 se), smaller than the official #10 effect (+0.66 %) -> part of #10's
   size is seed luck, but the sign generalizes. On clustered it is NOT negative on fresh seeds (official #6 -0.11 is noise).
   Fresh-seed value of v14a1 over v14s4 per 25-test-equivalent: sparse 2 tests x 36 x .0024 = +0.17, clustered 2 x 38 x .001 = +0.08.
Ordinary families on fresh seeds too (gen_fresh2.sh: dense t15 recipe n 425 slack 1.47 wf .21; windowed t03 recipe n 440 slack 1.17 wf .75; gen_sr rmax 1 p90 .10 p50 .50 lowmax 10):
| dense d15 | 8 | +0.078 % | .032 | 7/8 | +.06 +.05 +.11 +.09 |
| windowed w03 | 8 | +0.126 % | .018 | 8/8 | +.16 +.15 +.13 +.06 |
=> v14a1 > v14s4 on EVERY fresh family tested (sparse +.24, windowed +.13, clustered +.07/+.13, dense +.08 %).
   Fresh-seed expectation per 25-test set (family weights from the official per-test points): dense 6 tests ~277 pts x .078 % = +.22,
   windowed m=0 6 tests ~197 pts x .126 % = +.25, sparse +.17, clustered +.08, precedence/small/saturated ~0 => **v14a1 ~ +0.7 over v14s4 on fresh seeds**
   (x4 for the 100-test final if it is summed). Recommendation: v14a1 is the right final build; the official #10 size (+0.66 %) is partly luck, the sign is not.

## Steering knobs on fresh seeds (is v14a1's setting the right one?)
Sparse s10 (vs v14a1 seeds 1-2, run separately): ASR .75 +0.22 % (se .09), SPAG 32 +0.14 % (se .07), SPAU 0 +0.13 % (se .11), ASR 1 +0.04 %, SPHB 64 -1.28 %.
Holdout (solver seeds 3-4, run concurrently with v14a1): **v14ga = sparse-only ASR .75 + SPAG 32: -0.11 % (se .10, 8/16 wins)** -> the knob "gains" were selection noise.
Dense/windowed fresh: ASR .75 -0.03 / -0.08 %, ASR .35 +0.01 / -0.03 % (se ~.03) -> ASR .5 is at the optimum. => keep v14a1 exactly as it is.

## RANKED MINES (official points per 25-test set; fresh-seed basis)
1. **Formulation gap, ~+6 (true gap; displayed +7.4 includes max-of-many-submissions noise, ~+1 for a 100-500-submission account). NOT reachable by anything in our toolbox.**
   Evidence: (a) our formulation is saturated: 4x beam compute +1.3 local (+0.14 %), annealing after the beam 0, warm-start SA 0/16 improvements
   in ~0.9e9 proposals each, oracle best-of-15 official runs +1.24, polishers/recombination/Lagrangian all ~0 (FINDINGS);
   (b) the leaderboard shows the level is reachable by a PURE permutation local search: Zazmuz 913.01 at 3 MB (after abandoning a 110 MB version at 912.5),
   ilovenolan 914.36 at 7 MB and 911.46 at 5 MB by hour 19, cornna 912.5 at 3-6 MB, ChefChampion 912.4 at 9 MB. 3 MB = the two matrices as float and nothing else.
   ilovenolan's path (886 -> 894 -> 900 -> 903.7 -> 906 -> 908.4 -> 909.6 -> 910.9 -> 911.5 in ~15 submissions over 18 h) is iterative engineering of one local search,
   not a single trick. Our four clean-room annealers sit 1.6-1.8 % BELOW the beam with the same G and ~1 % of B more cost (agents stranded far from Smith rank).
   => the missing ~2.5 % between our annealers and theirs is the mine; it is about cost discipline in the local search, not compute (our SA does 11M moves/s already).
   Dig plan (not done here, needs an engineering loop): annealer whose moves keep the cost near Smith (cost-neutral exchanges of similar-ratio agents, block moves
   scored with exact O(1) cost, low start temperature from a strong start, LAMC-style cost multiplier annealed to 1), evaluated on mirror7 AND fresh seeds.
2. **Sparse-family beam width: +0.5 if a 4x sparse speedup existed.** 19 s (4x width) gives t10 +0.86 %, t23 +0.56 % (both seeds), 9.5 s gives 0/+0.07 %.
   Cheap width-for-lookahead trades (SPAG 32, SPAU 0) did not hold on holdout; SPHB 64 -1.3 %. No dig found. Build v14ga (below) is the failed dig.
3. **Assignment steering (v14a1 vs v14s4): +0.7 on fresh seeds, already harvested.** Generalizes on every family: sparse +.24 %, windowed +.13 %, clustered +.07/+.13 %, dense +.08 %.
   This is the main answer to the priority item: pick v14a1 for the finals.
4. Clustered width: t06 +0.43 % at 4x (+0.17 % at 2x) -> ~+0.15 official at 4x. No dig.
Not mines (measured): judge variance/portfolio (oracle +1.2, real <0), more time 2x (+0.36 local), annealer time (0), ASR retune (0), time limit 4.88 s (0 officially),
statement details (final = 100 fresh tests, 4 siblings per preliminary test, last positive submission is judged; Cost=B gives e^-1; nothing exploitable).

## Builds
- releases/v14ga/submission.cpp (64182 B; first line "// v14ga: ..."): v14a1 + sparse-only steering mix .75 and auction every 32 steps.
  Valid on all 24 benchmarks/*.in at ROUTE_SECONDS=1, CPU 4.68 s user on 500-dense and fresh s10, Windows syntax check 0 errors.
  Holdout prediction vs v14a1: sparse -0.11 % +- .10 (2 tests -> -0.08 +- .07 official), identical elsewhere. **Do not submit as the final; probe only if a slot is free.**
