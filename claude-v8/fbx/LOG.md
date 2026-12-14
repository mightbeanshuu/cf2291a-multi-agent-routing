# fbx/LOG.md — frontier-beam H work (13 Dec 2026). Appended as results arrive. Scores = raw local_scorer points on benchmarks/nw9; % vs champion ref (d01 49.159, d14 46.730, d15 44.365, s10 37.680, s23 36.557).

## 0. Baseline reproduced (fb0 = orc/fbm.cpp copy; fb1 = same + hooks)
- `./run5.sh ./fb0 FHT=1.0 FPHI=0.45 FBR=4` (2 passes, W 2000): d01 48.249 (-1.85 %, 3.7 s) d14 45.038 (-3.62 %, 4.2 s) d15 42.484 (-4.24 %, 6.6 s) s10 34.695 (-7.92 %, 7.4 s) s23 33.759 (-7.65 %, 7.6 s). CPU is 3.7-7.6 s, not 3 s, on the larger tests.
- NOISE: single pass with fixed alpha (FPASS=1 FGEST=92): d01 47.99 d14 45.58 d15 42.37; FGEST=84: 48.16 45.30 41.66; W 4000: 47.82 45.38 42.75. => trivial changes move a test by +-0.5 %..1 %; wider beam is not better. Any gain below ~0.5 % on the 3-dense mean is noise.
- Champion trajectories replayed through the frontier process (tr.py): op mix d01 single/append/prepend/join = 86/52/52/85, s10 143/89/76/142; open-end age at closure mean 26 (dense) / 61 (sparse), p90 55 / 121 (some sparse links exceed the BAND=200 table); fragments per level mean 13.6 / 31.1.

## 1. Step b first try: assignment-dual prices on future agents (static tables, zero run-time cost)
- FPR=1 (global AP duals, Hungarian), FPR=2 (per-level future-only AP duals, incremental Hungarian): H(end) = max over future partners of (adjusted link - partner slot price). Valid Lagrangian upper bound of the residual assignment value.
- d01/d14/s10: FPR=1 PHI 0: 46.96/45.07/34.15; PHI .1: 47.67/45.01/34.17; PHI .2: 46.28/43.83/32.45. FPR=2 PHI .1: 47.17/45.28/33.22; PHI .2 47.37/44.58/33.09. => all WORSE than the constant-offset baseline (48.25/45.04/34.69).
- Why (cal.py/feat.py on the champion trajectory, d01, 1184 end-level samples): realised end value r (link value minus its share of the regret increment) has sd 7.4 S-units. Best-future-link h1 predicts it with corr .67, residual sd 5.5. Hungarian-dual-priced value: corr .49 (dual degeneracy = noise). Exact per-state assignment value of the end (ends-vs-future AP, full residual AP): residual sd 5.4-6.6, no better than h1. Adding 2nd/3rd best, soft-max, number of stronger suitors, age: residual sd 5.3 at best.
  => competition between ends is NOT what makes h inaccurate; nothing static or assignment-based predicts the realised value of an end better than +-5 S-units.
- Crude per-link cost inside the adjusted link value vs realised regret increment (cost.py, champion d01): totals 806 vs 828 S-units, corr .77; per single link error sd 1.4-2.1, per join 5.0. The crude cost is unbiased, so the "cost-to-realise" level is right.

## 2. Step a first try: linear calibration from the champion trajectory
- Fit r ~ 14.8 + 0.79 h1 + 0.07 age (S-units). Theory H = E[r] - rbar/2 reproduces the hand-tuned PHI .45 at the mean (39.8 vs 39). Slope .8/.9 with PHI on the ridge and/or age term .07:
  d01/d14/d15: HT1 PHI.45: 47.99/45.58/42.37; HT.9 PHI.366: 47.56/44.85/42.39; HT.8 PHI.282: 47.21/45.62/42.20; HT.8 PHI.30 AGE.07: 48.12/45.56/42.48; HT1 PHI.47 AGE.07: 48.28/45.52/42.90.
  => all inside the noise band. Linear recalibration of H does not move the result.

## 3. Oracle diagnostics (fb2: FORACLE = champion order replayed as frontier states; FOSEED = replace the beam by the champion's state at a level)
- d01, FHT 1 FPHI .45 FBR 4 W 2000: the champion's state falls below the beam cut by level ~20 (34-160 S-units below; it holds 4-10 more fragments than the beam's states), yet from level ~100 on it would be rank 0 by 200-1000 S-units. The beam's best state loses ~4 S-units per level against the champion trajectory, uniformly.
- Seeding the beam with the champion's own state at level X0 (d01, n 275, champion 49.163): X0 0 -> 47.99; 30 -> 47.84; 60 -> 48.39; 100 -> 48.60; 150 -> 48.82; 200 -> 48.89; 250 -> 49.163.
  => even given the champion's exact state with only 75 agents left, the beam ends 0.56 % lower. The loss is spread over all levels, not an early-phase problem.
- Double counting among ends (sum of independent best partners minus greedy distinct-partner matching): ~1 S-unit per end (10-60 per state), slightly more in beam states. Small next to the 100+ gaps, but the whole beam (best minus cut) spans only 25-50 S-units.
- KEY TEST (apv.py): re-score dumped beam states with the EXACT residual assignment value (rows = open tails + future agents + dummy, cols = open heads + future agents + dummy, adjusted link values): at levels where the sum-of-best-links H ranks the champion's state LAST of 60 sampled beam states (x 60-95 and, after seeding at 200, x 215-250), the exact assignment value ranks it FIRST (gaps +3..+100 S-units). In the early phase (x 20-55) it is still below the top (gap -17..-78 vs -62..-205). The 60 beam states the beam considers equal (score sd ~5) differ by sd 15-40 under the assignment value.
  => the sum of independent end values is being exploited by the search; an exact per-state residual assignment is a far better H. Next: fb3 = incremental Hungarian per state.

## 4. fb3 = exact residual assignment per state (incremental Hungarian; step b done properly)
- fb3.cpp: every state carries its optimal residual assignment + duals; a child repairs the parent's matching with 0-3 shortest augmenting paths; children are expanded in decreasing order of the dual upper bound and expansion stops when the bound cannot enter the top W. Works: 0 failed augmentations, ~80 row scans per materialised child, W 100 = 2 s on d01.
- RESULT (raw, W 100): d01 46.41, with fragment penalty PHI .03/.08: 45.94/46.75 (d14 42.95/44.08); bridge BR 1/3/6: 46.20/46.27/45.85; BR 3 + PHI .03: 46.88 / d14 44.09. => WORSE than the sum-H baseline (48.25 / 45.04).
- Why: the search now exploits the COST side. Without penalty it carries ~20 fragments to the very end (20 fragments with 25 agents left) and the forced joins explode the regret (.025 -> .054 of B in the last 25 levels; champion total .0216). With a penalty it is impatient instead. Seeding with the champion's state: @100 -> 48.18, @200 -> 48.95 (sum-H: 48.60 / 48.89) = same ~5 S-units/level loss.
- Root cause measured (gaps.py on champion orders): adjacent fragments in final-path order are OUT of composite-ratio order 41-45 % of the time (d01 .41, d15 .42, s10 .45). The frontier state's "exact lower bound" (fragments sorted by ratio) is therefore far from the cost the links actually imply; an assignment relaxation is free to pair any tail with any head and never pays for the fragment order it implies.
  Gap filling in champion orders: 49 % of interior gaps are closed by exactly one future agent, 18 % by two, 12 % by three, 22 % by four or more.
  => next (step c taken to its end): keep the fragments in an explicit ORDER (insertion beam), which makes the cost of processed agents exact and turns the value-to-go into a per-gap bridge value.

## 5. ins = insertion beam with explicit fragment order (built before I learned claude-v8/ib/ib.cpp had already tested the idea; results agree with ib)
- ins.cpp: state = ordered fragment list, agent x goes into one position (new fragment / append / prepend / join the two neighbours), regret of processed agents exact. H per interior gap = max(best single bridge - LAMBDA, best out-link + best in-link - 2 PHI), all with the exact insertion cost of the bridging agent. W 1000.
- Raw: independent-ends only (FSB=0) PHI .45: d01 46.35 d14 43.74; PHI .5: 46.93 / 44.62 (-4.5 %). With the single-bridge term (LAMV .85-1.1): dies (fragment hoarding, no complete state) on d01, d14 43.7-44.0. => WORSE than the fbm baseline (48.25 / 45.04), same level as ib (45.4-46.1 on m9s t01).
- Seeded with the champion's state (d01): @100 -> 47.4-48.5, @200 -> 48.4-48.9 depending on PHI/LAMV (fbm: 48.60 / 48.89). No better.
- Trace after seeding at 200: the champion keeps 10-15 gaps open with 25-64 agents left; the beam prefers states with 6-9 and drops the champion's state by level 211 (60-140 S-units below best), yet the champion's state finishes 230 S-units above the beam's best. Per open gap H is ~40 S-units too low there: near the end the future agents' own links get poor (depletion), so the price of using one as a bridge falls; a constant PHI/LAMBDA cannot follow that. The exact assignment (fb3) does follow it but is blind to cost. Each repair of one side is exploited on the other.
- fbm with sum-H, seeded at 100 and 150 (mid levels): the champion's state is at the bottom of the beam within 10-15 levels there too. So the mis-ranking is not confined to the two ends.

## 6. VERDICT (kill criterion applied, 13 Dec): DEAD
Raw frontier beam after steps a, b, c: best is still the untouched baseline, -1.9 % (d01) / -3.6 % (d14) / -4.2 % (d15) vs champion; every H upgrade was neutral or worse. More than 1.0 % behind on dense -> stop. No polish comparison, no windows work. See REPORT.md.

# PART 2 — retune the champion on copies with local precedence edges (13 Dec)
## 7. Tuning set benchmarks/lp16
- 8 sources x 2 generator seeds: m9s t01 t03 t14 t15 t17, sp11 t10 t23 (s10 s23), clu11 t06 (c06); "a" = 0.25 n edges seed 11, "b" = 0.30 n edges seed 12; max rank difference 0.25 n. Script fbx/mklp16.sh.
- The stock generator gave 63-89 % agreement with Smith order (sparse 63-73 %), below the probe's 85-95 %. fbx/gen_locprec2.py thins the edges that disagree with Smith by rejection to a 90 % target (orientation still from the feasible reference order). Result: agreement 84-94 % on all 16, mean |rank diff| 0.107-0.130 n.
- Harness fbx/tune.sh (3 processes) + fbx/psweep.sh; results in fbx/res_lp16.txt. lp9 (generator seed 7) is left untouched as a hold-out.
- Base (k1t.cpp defaults, ROUTE_CLOCK 2.55), 16-test sum: seed 1 632.850, seed 2 632.847, seed 3 631.802.

## 8. One-at-a-time knob sweep on lp16 (2 seeds each vs base 3 seeds; fbx/ana.py res_lp16.txt)
Noise of the 16-test sum across seeds: sd .60, of which dense (10 t* tests) .14 and sparse+clustered (6 tests) .48. Dense sum is the sensitive statistic (se of a 2-seed mean vs base = .13); the full sum has se .55.
| config | d_all | d_dense (z) | d_other |
|---|---|---|---|
| rf3 R0F0=.3 | +0.64 | +0.52 (+4.1) | +0.12 |
| l213 FBLAM2=1.3 | +0.38 | +0.30 (+2.3) | +0.09 |
| rf7 R0F0=.7 | +0.15 | +0.02 | +0.13 |
| r1 FBROUNDS0=1 | +0.14 | +0.17 (+1.3) | -0.03 |
| l113 FBLAM1=1.3 | +0.11 | +0.12 | -0.01 |
| hb128 | +0.04 | +0.04 | 0.00 |
| l108 FBLAM1=.8 | -0.15 | +0.01 | -0.16 |
| asm1 GASM0=1 | -0.19 | -0.19 | 0.00 |
| asr1 GASR0=1 | -0.28 | -0.05 | -0.23 |
| l208 FBLAM2=.8 | -0.35 | -0.17 | -0.18 |
| d64 | -0.36 | -0.01 | -0.35 |
| hk6 | -0.44 | +0.05 | -0.49 |
| asr0 GASR0=0 | -0.50 | -0.25 (-2.0) | -0.25 |
| d256 | -0.50 | -0.18 | -0.32 |
| hk24 | -0.56 | -0.17 | -0.40 |
| asm2 GASM0=2 | -0.85 | -0.30 (-2.4) | -0.55 |
| hb32 | -0.89 | -0.21 | -0.68 |
| ht3 FBHT0=.3 | -2.37 | -0.87 (-6.9) | -1.50 |
| ht8 FBHT0=.8 | -2.66 | -0.98 (-7.7) | -1.69 |
=> lookahead weight .5 is a sharp optimum also with edges; steering stays useful; only the round split (.3) and the second-round cost multiplier (1.3) look positive. Confirmation with more seeds running.

## 9. Step 4 (structural): lower bound on uncharged regret of precedence edges that oppose Smith order (fbx/k1p4.cpp, -DPLB0=weight)
- Per opposing edge u->v (rank u > rank v, u unplaced): d(u,v) + sum over unplaced w ranked between of min(d(u,w), d(w,v)); kept per state incrementally, added to the cost in the state score; verified to reach exactly 0 on complete orders.
- Size of the bound: lp16 t01a 10 opposing edges, initial bound 0.00010 B; t17b 14 edges, 0.00013 B. That is 0.01 % of the score, 30x smaller than the champion's loss from the edges (t01 48.76 -> 48.60 = 0.33 %). The unavoidable regret is negligible; the loss comes from broken link structure, not from regret the state has not been charged. Weights 1 / 10 / 50 tested anyway (as a nudge to resolve opposing edges early).
- Result on lp16 (2 seeds, vs base 6 seeds): weight 1: all -0.74, dense -0.07 (z -0.7), other -0.67; weight 10: all -1.02, dense -0.35 (z -3.4); weight 50: all -2.26, dense -0.85 (z -8.2). => NEGATIVE: at its true size the bound does nothing on dense (and the extra pass costs a little on sparse/clustered); as a stronger nudge it hurts. Forcing opposing edges to be resolved early is wrong; the beam's own timing is better.

## 10. Confirmation of the two candidates on lp16 (6 seeds each, base 6 seeds: sum mean 632.568, sd .44; dense sd .13)
| config | seeds | d_all (se, z) | d_dense (se, z) | d_other (se) |
|---|---|---|---|---|
| l213 FBLAM2=1.3 | 6 | +0.477 (.23, +2.1) | +0.225 (.078, +2.9) | +0.252 (.22) |
| rf3 R0F0=.3 | 6 | +0.276 (.27, +1.0) | +0.313 (.090, +3.5) | -0.037 (.21) |
| rf3 + l213 | 4 | +0.328 (.23, +1.4) | +0.190 (.070, +2.7) | +0.138 (.18) |
| rf2 R0F0=.2 | 2 | +0.085 | +0.277 (+2.7) | -0.192 |
| rf4 R0F0=.4 | 2 | +0.001 | +0.155 (+1.5) | -0.154 |
| l216 FBLAM2=1.6 | 2 | +0.281 | +0.143 (+1.4) | +0.138 |
Per-seed sums: base 632.850 632.847 631.802 632.262 632.832 632.815; l213 632.932 632.836 633.253 632.503 633.342 633.403; rf3 633.293 632.995 632.504 632.000 633.274 633.001.
=> FBLAM2=1.3 passes the 2-se rule on the whole set (+0.075 %, z 2.1) and on dense (z 2.9). R0F0=.3 passes on dense only (z 3.5), not on the whole set (z 1.0). They do not add up. Both were picked as the best 2 of 19, so the z values are optimistic. Hold-out (lp9) and edge-free (m9s, sp11) checks running.

## 11. Hold-out and edge-free checks (3 seeds each; base, l213, rf3 run one after another, NOT interleaved)
| set | base mean (sd) | l213 diff (z) | rf3 diff (z) |
|---|---|---|---|
| lp9 (hold-out, precedence copies, generator seed 7) | 364.704 (.19) | +0.222 = +0.061 % (+1.2) | +0.035 = +0.010 % (+0.2) |
| m9s (edge-free dense/windowed) | 369.896 (.05) | -0.211 = -0.057 % (-3.9) | -0.027 (-0.2) |
| sp11 (edge-free sparse) | 287.659 (.18) | +0.181 = +0.063 % (+1.3) | +0.566 = +0.197 % (+3.5) |
- WARNING on my own statistics: R0F0 is only read when rounds==2 && !spIid && !wall, so on sparse-iid instances the rf3 binary should behave exactly like base, yet it shows "+0.197 %, z 3.5" on sp11. Seed-to-seed sd from 3 runs understates the real run-to-run noise (clock-driven widths + varying load from the other agent). All z values above are therefore optimistic. Interleaved A/A/B run (base, l213, identical copy baseB, rf3 back to back per seed, seeds 7-12 on lp16; base/rf3/baseB on sp11) started to get an honest null.

## 12. Interleaved A/A/B (per seed: base, l213, baseB = identical copy of base, rf3 back to back; paired differences vs base; fbx/anail.py)
- lp16, seeds 7-12 (base sums 633.124 631.855 632.194 632.506 632.840 632.285):
  baseB (null): all -0.012 (se .24), dense +0.036 (se .08). l213: all +0.304 (se .22, t 1.4), dense +0.099 (se .06, t 1.6). rf3: all +0.250 (se .20, t 1.2), dense +0.090 (se .09, t 1.1).
- sp11, seeds 4-7: rf3 +0.430 (se .23, t 1.9); baseB +0.129 (se .15).
- Family check (debug build): sp11 t10/t43 and lp16 s10a are sparse-iid with rounds = 1; clustered c06 is pathFam with rounds = 1; only the t* tests run 2 rounds. So R0F0 is INERT on sparse and clustered: the "+0.20 % z 3.5" and "+0.15 % t 1.9" of rf3 on sp11 are two null results. A nominal z of 3.5 from 3 seeds therefore means nothing on the sparse set; only interleaved, paired runs are trustworthy.
- Honest effect sizes: FBLAM2=1.3 +0.05 % on lp16 (t 1.4), R0F0=.3 +0.02 % on the dense half (t 1.1). Neither passes the 2-se rule. The earlier "+0.31 dense, z 3.5" for rf3 and "+0.48, z 2.1" for l213 were inflated by picking the best 2 of 19 and by non-interleaved timing.
- Second interleaved batch (l213 vs base, lp16 seeds 13-18, and m9s seeds 4-7) running to settle l213.

## 13. Final interleaved result for FBLAM2=1.3 (l213) and verdict of Part 2
- lp16, 12 interleaved paired seeds (7-18): l213 - base = +0.376 on the 16-test sum (se .150, t +2.5) = +0.059 %; dense half +0.125 (se .045, t +2.8); sparse+clustered +0.251 (se .130, t +1.9). Per-seed: -0.34 +0.91 +0.44 +0.89 -0.07 -0.02 -0.26 +0.25 +1.17 +0.00 +0.94 +0.60 (8 of 12 positive, 1 zero).
- m9s (edge-free dense), 4 interleaved paired seeds: +0.032 (se .061) = no loss. The earlier "-0.057 %, z -3.9" was a non-interleaved batch artefact.
- lp9 hold-out (non-interleaved, 3 seeds): +0.061 % (z 1.2). sp11 (non-interleaved): +0.063 % (z 1.3).
- ACCEPTED by the 2-se rule: FBLAM2 1.0 -> 1.3 (cost multiplier of the main beam rounds). Size +0.06 % on precedence copies, neutral on edge-free. These 12 seeds were run after the knob was picked, so they are free of selection bias.
- NOT accepted: R0F0=.3 (+0.02 % on the dense half, t 1.1, inert elsewhere), FBROUNDS0=1, FBLAM1, FBHB0, FBHK0, FBDORD0, GASR0/GASM0 (all within noise or worse), FBHT0 .3/.8 (clearly worse, -0.4 %), precedence regret bound PLB (bound is 0.01 % of the score; neutral at weight 1, worse above).
- Not done: curve around FBLAM2 (1.15/1.45; 1.6 gave +0.28 on 2 non-interleaved seeds), FBLAM2 by family, interleaved sp11 check for l213.
- Method note for later tuning: with another agent loading the machine, compare only back-to-back paired runs; an identical binary showed "z 3.5" on sp11 otherwise.
