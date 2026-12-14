# fbx — can the frontier beam beat the champion? (13 Dec 2026)

**Verdict: DEAD.** After calibration (a), prices / exact assignment (b) and sharper cost-to-go up to an explicit fragment order (c), the raw frontier beam is still 1.9-4.2 % behind the champion on the dense window-free tests and 7.7-7.9 % on the sparse ones. No variant improved on the untouched prototype beyond noise. Kill criterion (more than 1.0 % behind raw on dense at ~3 s) is met by a wide margin; polish at equal CPU and windows were therefore not done.

## Raw scores per step (benchmarks/nw9, local_scorer points; % vs champion ref 49.159 / 46.730 / 44.365 / 37.680 / 36.557)
| step | variant | d01 | d14 | d15 | s10 | s23 | CPU s (d01..s23) |
|---|---|---|---|---|---|---|---|
| 0 | prototype fbm, HT 1 PHI .45 BR 4, 2 passes, W 2000 | 48.249 (-1.85) | 45.038 (-3.62) | 42.484 (-4.24) | 34.695 (-7.92) | 33.759 (-7.65) | 3.7-7.6 |
| 0 | same, 1 pass, alpha fixed (FGEST 92) | 47.986 (-2.39) | 45.581 (-2.46) | 42.366 (-4.51) | 34.547 (-8.31) | 33.269 (-8.99) | 1.5-3.1 |
| 0 | same, W 4000 | 47.818 | 45.384 | 42.750 | 34.384 | 33.407 | 3.2-7.0 |
| a | slope .8-.9 + age term from champion-trajectory regression (5 settings) | 47.09-48.28 | 45.23-45.62 | 42.18-42.90 | - | - | 1.8-3.5 |
| b | static assignment-dual prices, global (FPR=1), best PHI | 47.67 | 45.07 | - | 34.17 | - | 2.6-8.7 |
| b | per-level future-only duals (FPR=2), best PHI | 47.37 | 45.28 | - | 33.22 | - | 2.3-7.0 |
| b | fb3: exact residual assignment per state, W 100, best of 7 settings | 46.88 | 44.09 | - | - | - | 2.5-3.5 |
| c | bridge weight inside fb3 (BR 1/3/6) | 45.85-46.27 | 42.67-43.72 | - | - | - | 2.8-4.1 |
| c | ins: explicit fragment order, exact cost, per-gap bridge H, W 1000, best | 46.93 | 44.62 | - | - | - | 2.3-2.6 |
Noise: trivial changes (alpha, W) move a single test by 0.5-1 %, so differences inside row 0 / row a are not signal. Sparse tests were skipped for variants that were already worse on dense.
Polished scores: not re-measured (criterion not reached). The only polished figures are the prototype's from orc/REPORT.md (48.93 / 46.48 / 43.81 / 36.51 / 35.64 after 3 s lsx), which I did not re-run.

## What was verified (measured here)
1. The baseline reproduces exactly (fb0 = orc/fbm.cpp).
2. Champion order replayed as frontier states (tr.py, fb2 FORACLE): the champion's state falls out of the beam by level ~20 while holding 4-10 more fragments than the beam's states, and from level ~100 would be rank 0 by 200-1000 S-units.
3. Seeding the beam with the champion's own state (d01, champion 49.163): at level 0 / 60 / 100 / 150 / 200 / 250 -> 47.99 / 48.39 / 48.60 / 48.82 / 48.89 / 49.163. With only 75 of 275 agents left the beam still loses 0.56 %. The loss is ~uniform per level, not an early-phase effect. Same test for fb3 (48.18 @100, 48.95 @200) and ins (<= 48.5 @100, <= 48.9 @200).
4. Per-end prediction (feat.py, champion trajectory d01, 1184 samples): realised end value sd 7.4 S-units; best future link predicts it with residual sd 5.5; second/third best, soft-max, stronger-suitor count, age, exact ends-vs-future assignment, full residual assignment: 5.3 at best. Hungarian dual prices are worse (corr .49 vs .67).
5. Crude link cost vs realised regret increment (cost.py): totals 806 vs 828 S-units, corr .77, so the cost level is unbiased.
6. Re-scoring dumped beam states with the exact residual assignment (apv.py): where sum-H ranks the champion's state last of 60, the assignment value ranks it first (levels 60-95, 215-250). The 60 states the beam treats as equal (sd ~5) differ by sd 15-40.
7. But searching against that value (fb3) is worse: it carries ~20 fragments to the end and the forced joins double the regret (.054 of B vs .0216).
8. gaps.py: adjacent fragments in the champion's final order are out of composite-ratio order 41-45 % of the time, so the "exact lower bound" of a fragment set is loose exactly where the search can exploit it. 49 % of gaps are closed by one agent, 22 % by four or more.

## What is inferred (not proven)
- The frontier state has 25-45 open ends; any per-end error of a few S-units sums to more than the whole beam spread (best minus cut = 25-50 S-units), and the search selects the states whose errors are favourable. A prefix beam has one open end and an exact prefix cost, which is why it is better conditioned.
- Near the end of the order the price of a bridging agent falls (depletion of future-future links), which no constant offset follows; the assignment follows it but cannot see order cost. I did not find a value that is right on both sides at once.
- Wider beams do not help (W 2000 vs 4000 measured); I did not test W above 4000 here (orc reports 6000 = no gain).

## Not done
Polish at equal CPU, sparse tests for b/c variants, windows/precedence design. Insertion-order beam was not pursued beyond ins.cpp since claude-v8/ib/ib.cpp had already saturated at the same level.

## Commands (from claude-v8/fbx)
- `./run5.sh ./fb0 FHT=1.0 FPHI=0.45 FBR=4` (baseline); `TESTS="d01 d14" ./sweep.sh ./fb3` with lines of VAR=VAL on stdin.
- Prices: `./run5.sh ./fb1 FHT=1 FPHI=.1 FBR=4 FPR=1` (or FPR=2). Calibration: `FAGE=.07 FHT=.8 FPHI=.30`.
- Oracle trace: `FORACLE=champ/d01.out FHT=1 FPHI=0.45 FBR=4 FPASS=1 FGEST=92 ./fb2 < ../../benchmarks/nw9/d01.in 2>&1 >/dev/null | grep ^OR`; seeding: `./seed.sh d01 200 FHT=1 FPHI=0.45 FBR=4 FPASS=1 FGEST=92`, `./seedi.sh ./ins d01 200 FGEST=92 FSB=0 FPHI=0.5`.
- Offline: `python3 tr.py INST ORDER`, `feat.py INST ORDER ADUMP`, `cost.py`, `gaps.py`, `apv.py INST ADUMP STATEDUMP` (dumps via FDUMPA / FSDUMP in fb1 / fb2).
Files: fb0-fb3.cpp, ins.cpp, LOG.md (all numbers).

---
# PART 2 — champion retune on copies with local precedence edges (same day)
Set: benchmarks/lp16 = m9s t01 t03 t14 t15 t17, sp11 t10 t23, clu11 t06, each with 0.25 n (seed 11, "a") and 0.30 n (seed 12, "b") local edges. The stock generator gave 63-89 % agreement with Smith order; fbx/gen_locprec2.py thins opposing edges to a 90 % target: all 16 copies now 84-94 %, mean rank difference 0.107-0.130 n. Harness fbx/tune.sh (3 processes), fbx/psweep.sh, analysis fbx/ana.py (unpaired) and fbx/anail.py (interleaved, paired).

| knob | lp16 effect on the 16-test sum (base 632.57) | verdict |
|---|---|---|
| FBLAM2 1.3 | +0.376, se .150, t 2.5 (12 interleaved paired seeds) = +0.059 %; m9s +0.03 (se .06); lp9 hold-out +0.06 % | ACCEPT |
| R0F0 .3 | dense half +0.09, t 1.1 (6 interleaved seeds); inert on sparse/clustered | no |
| R0F0 .7, FBROUNDS0 1, FBLAM1 .8/1.3, FBLAM2 .8, FBHB0 32/128, FBHK0 6/24, FBDORD0 64/256, GASR0 0/1, GASM0 1/2 | -0.9 .. +0.15, 2 seeds, inside noise or negative | no |
| FBHT0 .3 / .8 | -2.4 / -2.7 (-0.4 %), z -4 to -8 | no, .5 is a sharp optimum |
| precedence regret bound (k1p4.cpp, PLB0 1/10/50) | -0.7 / -1.0 / -2.3 | no; the bound is only 0.01 % of the score |

Verified: FBLAM2=1.3 gain on post-selection interleaved seeds; no loss on m9s interleaved; R0F0 inert on sparse/clustered (debug build shows rounds = 1 there). Inferred: that lp16 resembles the judge's edges (two matched statistics only); transfer of +0.06 % to the judge. Caveat: non-interleaved comparisons on this machine are unreliable (an identical binary scored "z 3.5" on sp11).
Commands: `claude-v8/fbx/mklp16.sh`; `claude-v8/fbx/tune.sh lp16 SEED l213 -DFBLAM2=1.3`; `SRC=claude-v8/fbx/k1p4.cpp claude-v8/fbx/tune.sh lp16 1 plb1 -DPLB0=1.0`; `python3 anail.py res_il_lp16.txt`.
