# why/LOG.md — headroom hunt + autopsy (13 Dec 2026). Appended as results arrive.

## 0. Baseline (champion k1clk, ROUTE_CLOCK 2.55, seeds 1-16, 4 in parallel)
| inst | n | ref (task) | 16-seed mean | sd | min | max |
|---|---|---|---|---|---|---|
| nw9 d01 | 275 | 49.159 | 49.191 | .027 | 49.142 | 49.219 |
| nw9 d14 | 315 | 46.730 | 46.711 | .022 | 46.683 | 46.774 |
| nw9 s10 | 450 | 37.680 | 37.625 | .079 | 37.479 | 37.775 |
Target for "found headroom" = +0.3 % over the 16-seed MAX (stricter than the task's ref): d01 49.367, d14 46.914, s10 37.889.

## 1. First probes (13 Dec)
- Champion 100 seeds @2.55: d01 mean 49.195 sd .027 max 49.239; d14 mean 46.717 sd .025 max 46.774; s10 mean 37.626 sd .065 max 37.775 (min 37.44). Dense seeds are tight (sd .05 %), sparse wide (sd .17 %, range .9 %).
- Union-mask re-solve (mk.py mask + champion on masked instance, true-instance score): d01 hard top-8/30 = best parent exactly, top-100 hard 49.229, soft(-15) 49.2545 (+0.03 % over best parent). d14 soft 46.753 / hard 46.742 (< best parent 46.774).
  s10: hard top-8 36.72, top-30 37.38, top-100 37.60, soft 37.51-37.64, all BELOW the best parent 37.775; hard top-2 = 36.39 (!), top-8 at 8x compute 37.34.
  => on sparse the beam cannot even re-find a parent inside the union graph of 2-8 parents (forced-link structure defeats its guidance); recombination by masked beam is dead on sparse, neutral on dense.
- Beam-GA (ga.py: child = champion on soft-masked union of 3 random top-30 parents, 112 children, d01): children 49.19-49.25, no ratchet (best stays 49.2545).
- fbm + lsx polish, d01: 3 s 48.96, 20 s 49.12, 120 s (T0 4) 49.149, 120 s (T0 6) 49.096 -> a structurally different pipeline converges to champion level -0.1 % given 60x polish time. s10: 20 s 36.85, 120 s 37.07 (champion mean 37.63).
- lsx 120 s polish (T0 4) of the best d01 order: unchanged (49.2545).

## 2. Long warm annealing (lsx as a walker; NOTE lsx's temperature runs T0 -> T1 with T1 default 6, i.e. `LX_T0=4` is a walk at T 4->6 that returns the best state VISITED, not a cooling polish)
- s10, from the best champion seed (c_2.55_7 = 37.775): 60 s T0 4 -> 37.809; T0 8 -> 37.813. Cooling schedules (8->1, 6->.5, 4->.5, 12->1; 60 s) are no better (37.809 / 37.775). Cold quench of a walk result: +0.
- s10 iterated walk (cyc.sh: each round 2 walkers from the pool best, best goes back): 4 rounds x 45 s -> 37.813, 37.813, 37.851, 37.855; then 120 s rounds (T 8 and T 6): 37.860, 37.864, ... (slow: ~+0.012 %/round).
  37.864 = +0.24 % over the best of 100 champion seeds, +0.63 % over the champion's seed mean (37.626), +0.49 % over the task's reference 37.680.
  What changed vs the start order: S/link 84.43 -> 85.04, R/link .1439 -> .1461, regret .0510 -> .0541 (buys links with regret).
- d01: fbm start + 300 s walk (T 4->6) = 49.206 (champion seed mean 49.195, max 49.239); T 3->6 = 49.135; fbm(W 4000, HT .9) + 60 s = 49.195. Three structurally different pipelines land within 0.1 % of each other while sharing ~52 % of links.
- d01 beam-GA over the mixed pool (300 s, 2 workers, 300+ children): best stays 49.2545 (children 49.19-49.25).

## 3. Phase 1 result table (after the dense batches finished; all scores local_scorer points)
| inst | champion ref / 100-seed mean / max | best known | how | vs mean | vs best seed |
|---|---|---|---|---|---|
| nw9 d01 | 49.159 / 49.195 / 49.239 | 49.2545 | champion on soft union-masked instance (S-15 off the 100 seeds' links) | +0.12 % | +0.03 % |
| nw9 d14 | 46.730 / 46.717 / 46.774 | 46.7822 | beam-GA child (soft union mask of 4 parents) | +0.14 % | +0.02 % |
| nw9 s10 | 37.680 / 37.626 / 37.775 | 37.8644 | best seed + iterated warm lsx walks (saved: why/s10_best_37.864.ord) | +0.63 % | +0.24 % |
Dense methods that found nothing above those numbers (d01 and d14 each, about 25 min of 2-worker compute): 100 seeds; hard/soft union-mask re-solve; beam-GA 300 s (300 children);
ILS (perturb + lsx 0.6 s, true-objective acceptance) 1214 / 1109 iterations: +0; fbm + 300 s walk: d01 49.206, d14 46.712 (= champion seed mean); warm walks T 6 / 8, 120 s from the best: +0.
(Coordinator's later fact: width-100k beam gives d01 49.291 = +0.2 % over the seed mean. That is the dense ceiling seen by anyone so far.)
Sparse: champion 4x compute (clock .6, 12 seeds) mean 37.70, max 37.784. Single-lineage walks from typical seeds: seed 1 37.558 -> 37.613 (stalls), seed 3 37.623 -> 37.756.

## 4. Autopsy of the s10 oracle (A = 37.864) in the seed-1 beam (own result B = 37.558); tools tr.sh, autopsy.py, k1tr2 (= k1tr + ROUTE_TRX=1 component dump: TX lines for Oracle / Best proposal / Median survivor)
- With the oracle force-kept the beam's final answer IS the oracle (37.8644): the final pick is right, the pruning on the way is wrong.
- Main call (We 940-3800): the oracle would have been dropped at 190 of 450 depths. First at depth 31 (rank 1633 of 1297, gap 1.1e-3), then 65, 174-175, 185-186, 193, a run 225-231, 256-263, 270-271, and at EVERY depth from 275 to the end.
  Depth 285-435: rank 12x-90x the beam width, gap to the best proposal 4-8e-3 objective units (= 0.4-0.8 % of score = 170-330 S-units; one S-unit = 2.4e-5). Before depth 225 the gap is 0.3-1.2e-3 (in the beam's own spread: best-to-median survivor 1.1-1.6e-3).
- Component split at those depths, oracle minus best proposal / minus median survivor (1e-3 units):
  depth 300: prefix f -3.2 / -4.2 (links -2.6, cost -0.6..-1.6); H-in -0.2 / +0.1; H-out -0.5 / +0.7
  depth 345: prefix f -6.8 / -8.7 (links -4.0..-5.9, cost -2.8); H-in +0.1 / +1.6; H-out +0.0 / +2.2
  depth 360: prefix f -9.6 / -8.8 (links -6.4..-5.0, cost -3.2..-3.8); H-in +0.4 / +0.1; H-out +1.4 / +1.5
  depth 405: prefix f -0.8 / -2.4 (links +3.6 / +1.5); depth 435: links +5.9 / +7.2, cost -5.1 / -5.6.
  => the oracle is BEHIND ON THE PREFIX (links made and regret paid) by up to 0.9 % around depth 330-375, and wins it all back plus 0.8 % in the last 90 placements. The lookahead H credits its leftover set with only +0.0..+0.2 % of that; auction price is inside H-out and does not carry it either.
- Position profile (tailprof.py), W/link = S - lam R: champion 100 seeds: mid (20-75 %) 75.3, 80-90 % 70.4, 90-95 % 66.9, last 5 % 64.5 -> tail deficit 1.71 % of score (sd .24). Oracle: mid 74.4, 74.3, 70.7, 71.2 -> deficit 0.49 %.
  Same instance family numbers: d01 tail deficit 0.28 %, d14 0.64 %. The oracle's ancestor (seed 7, 37.775) had 1.91 %: the walk bought +1.4 % in the tail for -0.6 % in the middle and -0.3 % regret.
- What predicts the realised tail value of a leftover set (est.py, 40-60 champion orders + oracle, S-units per leftover link):
  depth 80 % (90 left): realised 66.9 (sd 1.06). H-like estimate from the beam's static lists (top-12 partners inside a +-128 rank band): mean 72.7, corr +0.61. Assignment on the same lists: corr +0.72.
     With all remaining agents as candidates (no band, no top-12 cut): independent-best corr +0.82, assignment corr +0.95 (mean 67.8).
  depth 90 % (45 left): realised 64.2 (sd 1.89); unrestricted assignment mean 64.5, corr +0.99 (the beam realises the assignment value of whatever set is left); unrestricted independent-best corr +0.81.
  Oracle vs its ancestor at depth 90 %: realised 69.2 vs 61.9 (+7.3/link x 45 = 0.85 % of score); static-list H sees 66.45 vs 66.30 (+0.15); unrestricted assignment sees 69.17 vs 62.88 (+6.3).
  => MECHANISM (verified on this instance): the tail's value is fixed by WHICH agents are left, an assignment over the leftover set predicts it almost exactly, and the beam's lookahead (static top-12 lists in a rank band, independent maxima) cannot see it.

## 5. First scoring change tried: rebuild the lookahead lists from the still-unplaced agents (k1w.cpp = sp11/k1t.cpp + env RB_P period, RB_S start fraction, RB_B band)
nw9 s10, 8 seeds, judge budget: base 37.642; RB_P 8 S .5 37.610; RB_P 16 S .5 37.648; RB_P 8 S 0 37.644; RB_P 8 S .7 37.622; RB_P 8 S .5 band 450 37.602. (se of an 8-seed mean about .025) -> FLAT. Rebuilding the lists alone is not enough.

## 6. Clustered family check (m11 t06, champion 38.93)
The beam does run there (two calls, We 300 and 1639) but the final order comes from the annealer behind the family gate. Feeding the champion's own final order to k1tr: outside the beam at 67 of the first 73 depths, ranked last among proposals from depth ~35 (28647 of 30600), and at depth 73 its next agent is not even generated (NG: outside the child window) -> LOST.
=> a beam-side autopsy is meaningless for clustered; the method there is the annealer, and the coordinator's 60 s walks (+0.7..0.8 %) say that family is simply compute-starved annealing.

## 7. Task B (coordinator): the one scoring change at judge budget on benchmarks/sp11 (8 sparse tests), 2 seeds, paired vs base (same binary k1w, env off)
Change = lookahead partner lists rebuilt every 16 layers from depth 50 % on, from the agents still unplaced in any beam state, band counted in unplaced ranks (RB_P=16 RB_S=0.5).
seed 1: base 288.033, change 287.982; seed 2: base 287.932, change 288.069. 16 pairs: mean +0.016 % (sd of pair differences 0.47 %, se 0.12 %), 7 wins / 16. FLAT (the base's own seed-to-seed sd per test is 0.37 %).
Not run: the stronger version (longer lists, FBHK0 24/40, with the rebuild). The command was first cut off by the user's Stop and then refused by the permission check when I repeated it after the resume, so I left it.
Why a late-only fix cannot work (from section 4): at 80 % depth the leftover set is already fixed and the beam completes it at its assignment value (r .95-.99). The choice that matters is which agents are consumed between about 55 % and 80 % depth, where the leftover is 90-200 agents; a full-candidate estimate there costs about 30 us per state, more than the whole per-state budget.

## 8. Sparse copy WITH precedence edges (benchmarks/lp9 s10: 135 edges, 92 windowed agents), champion seed 1 = 35.643, tail deficit 2.08 %
3 x 60 s walks: T 6 -> 35.705, 35.733, 35.848 (+0.57 %); T 8 -> 35.680, 35.714, 35.714 (+0.20 %). The tail deficit stays (2.16 %): here the walk gained in the middle (71.0 -> 71.6 W/link), not in the tail.
lp9 t17 (windowed + edges): 3 x 60 s walk = +0.000. lp9 t01 champion tail deficit 0.07 %, t17 0.50 %.

## 9. FINAL REPORT (the harness refused to let this agent create REPORT.md, so the report lives here)

### Bottom line
- Dense copies: no order 0.3 % above the champion that any of six methods could find. Best known is +0.03 % (d01) and +0.02 % (d14) over the best of 100 champion seeds.
- Sparse copy: a better order was found: 37.864 against a champion seed mean of 37.626 (+0.63 %; +0.49 % over the task's reference 37.680; +0.24 % over the best of 100 seeds). It took about 12 minutes of iterated warm annealing from the best seed, so it is not a judge-budget method.
- The sparse autopsy gives a clear mechanism (the leftover set at the end), but the one scoring change derived from it is flat at judge budget.
- Everything found here with 30-100x compute adds up to roughly 2.6 of the 6.2 points (my conversion). The rest is not available on our copies with our methods.

### Phase 1 table: section 3. Saved orders: d01_best_49.2545.ord, d14_best_46.7822.ord, s10_best_37.864.ord (re-scored). m9s t01 not run: nothing on dense to confirm.

### Phase 2 mechanism (sparse, one oracle, one beam seed): section 4
Gap carried by term, oracle minus best proposal / minus median survivor, % of score:
| depth | prefix (links - regret) | links | regret | lookahead in | lookahead out (incl. auction) |
|---|---|---|---|---|---|
| 300 | -0.32 / -0.42 | -0.26 | -0.06 / -0.16 | -0.02 / +0.01 | -0.05 / +0.07 |
| 345 | -0.68 / -0.87 | -0.40 / -0.59 | -0.28 | +0.01 / +0.16 | +0.00 / +0.22 |
| 360 | -0.96 / -0.88 | -0.64 / -0.50 | -0.32 / -0.38 | +0.04 / +0.01 | +0.14 / +0.15 |
| 435 | +0.07 / +0.16 | +0.59 / +0.72 | -0.51 / -0.56 | -0.18 / -0.15 | -0.10 / -0.10 |
Around 65-85 % depth the oracle is behind on the prefix by up to 0.9 % and wins it back plus 0.8 % in the last 90 placements; the lookahead credits its leftover set with 0.0-0.2 % of that. The realised tail value is set by which agents are left: an assignment over all remaining agents predicts it with r .95 (80 % depth) and .99 (90 %); the beam's static lists (top 12 in a +-128 rank band, independent maxima) give r .61 and are 5.8 S-units per link too optimistic.

### Task B: section 7 (flat: +0.016 %, sd 0.47 %, se 0.12 %, 7/16). The 9-instance check was not run because the change is flat on its own family. The longer-list variant (FBHK0 24/40) was not run: needs the user's go-ahead.

### Phase 3: official-test properties that could still differ, ranked by the share of the remaining ~3.6 points they could explain
1. Placement of the precedence edges (up to ~2): every official test has ~n/4 edges, our tuning copies had none until lp9; with edges the search is less converged. Only the count and the 85-95 % Smith agreement were probed. Unmeasured: chain depth, whether edges sit on windowed agents, rank-gap distribution.
2. Fine structure of sparse and clustered tests (1-2): these copies miss the champion's official scores by the most (-0.6, -0.9, +2.8, -0.4 %) and hold the largest bound room. Unmeasured: shape of S inside the strong band, R on the strongest links, cluster sizes and cross-cluster values.
3. Structure in R (up to 1): row and column effects were probed for S only.
4. Cost side (up to 0.5): Smith-ratio ties and cheap-to-move agents outside #11/#24.
5. Judge timing and memory (up to 0.3): already measured.

### Verified vs inferred
Verified by runs here: all scores, trace depths/ranks/component splits, tail profiles, estimator correlations, both flat results for the change.
Inferred: that the tail mechanism generalises beyond s10 (the lp9 s10 walk gained in the middle, not the tail); the point conversion; the Phase 3 ranking.

### Commands (from the project root)
- Champion: `ROUTE_SEED=1 ROUTE_CLOCK=2.55 claude-v8/frag/bin/k1clk < INST > OUT`; score `./bin/local_scorer INST OUT`
- Population: `claude-v8/why/seeds.sh d01 2.55 1 100`; union mask: `claude-v8/why/um.sh s10 8 hard 0 1 2.55 1`
- Beam-GA: `NW=2 python3 claude-v8/why/ga.py d14 300 4 40 4,8,15 2.55 gam`; ILS: `python3 claude-v8/why/ils.py d01 360 2 best 2 0.6`
- Walk: `LS_INIT=order LX_T0=6 LS_SEC=60 claude-v8/lsx/bin/lsx < INST > OUT`; iterated: `claude-v8/why/cyc.sh s10 10 120 8,6`
- Trace: `claude-v8/why/tr.sh INST ORDER 1 PREFIX`; `python3 claude-v8/why/autopsy.py INST ORDER_A A.tr ORDER_B B.tr`
- Component dump: `clang++ -std=c++17 -O2 claude-v8/why/k1tr2.cpp -o k1tr2`; run with `ROUTE_TRX=1 ROUTE_ORACLE=order` (TX lines on stderr)
- Tail profile: `python3 claude-v8/why/tailprof.py INST order...`; estimators: `HK=449 python3 claude-v8/why/est.py INST 0.9 450 order...`
- Change A/B: `python3 claude-v8/why/ab.py NAME 2 1 sp11/t10,...,sp11/t44 claude-v8/why/k1w RB_P=16 RB_S=0.5` (results in ab_results.txt)

## 10. TAILBEAM (coordinator's follow-up task): tail-phase beam scored by the exact residual assignment (tailbeam.cpp, tb.sh, tbset.py; raw lines in tb_results.txt)
Tool: `tailbeam INSTANCE ORDER D0 [W]`, env TB_LAM (weight of the assignment term), TB_COST 0/1/2 (edge cost term: none / backward-pair regret / between-rank surrogate, static over the tail), TB_CW, TB_WF (window + precedence filter on edges, default on), TB_VERB.
State score = exact links - kappa*regret so far + TB_LAM * max-weight assignment (rows = last + unplaced, cols = unplaced + dummy). Children: bound = parent - u[last] - v[t], processed in bound order, one augmenting path each, stop when the bound is below the W-th exact score. Output = better of input and beam order by the true objective.
- Sanity: D0 = n-1 returns the input order; every score below is from ./bin/local_scorer.
- Cost: about 1.2 exact repairs per kept state, about 42 Dijkstra steps per augmenting path (the one free column is far away). W 200, tail 150: 0.44 s CPU alone (1.1-1.4 s with three in parallel on the shared machine).
- The first version ignored windows in the assignment: on sp11 (92 windowed agents each) the raw beam was -0.23 % against the champion's own tail (root bound 70.8/link vs 65.3 realised). With edges filtered by window/precedence feasibility the raw beam turns positive.
- Mode choice, W 200, tail 150, 9 sparse orders (sp11 x 8 + nw9 s10; champion seed 1), mean gain after keeping the better order:
  no cost term +0.170 %; LAM .9 +0.174 %; backward-pair regret +0.147 %; surrogate CW .3 +0.234 %, .5 +0.218 %, .75 +0.229 %; surrogate .5 + LAM .9 +0.232 %. -> the surrogate cost term helps (about +0.06 %); the weight on the assignment is flat between .9 and 1. Setting used below: TB_COST=2 TB_CW=0.5 TB_LAM=0.9.
- Grid (TB_COST=2 TB_CW=.5 TB_LAM=.9), 9 sparse champion seed-1 orders, mean gain over the champion's own order / mean CPU with 3 running in parallel (solo is about 2.5x faster: W 200 tail 150 = 0.44 s solo):
  tail 120: W 200 +0.154 % 0.66 s | W 1000 +0.268 % 2.9 s | W 4000 +0.357 % 11.0 s
  tail 150: W 200 +0.232 % 1.13 s | W 1000 +0.321 % 5.1 s | W 4000 +0.438 % 19.5 s
  tail 180: W 200 +0.249 % 1.78 s | W 1000 +0.387 % 7.8 s | W 4000 +0.545 % 31.0 s
  per test at tail 180 W 4000: t10 +.63 t23 +.40 t30 +.53 t31 +.59 t41 +.59 t42 +.36 t43 +.27 t44 +.69 s10 +.83. No test loses (output is max of input and beam).
  Kill criterion (under +0.2 % at W 1000) not triggered; but the +0.3 % level needs W 1000 = 2-3 s solo CPU, not 0.6 s.
- Solo CPU (one process): identical to the grid figures (tail 150 W 200 1.12 s, W 1000 5.04 s; tail 180 W 1000 8.11 s). The windowed sp11 tests cost about 2.5x nw9 s10 (0.44 s), because filtered edges make the augmenting paths longer. So the grid CPU is real, not load.
- Oracle-prefix check (nw9 s10, s10_best_37.864.ord): raw beam vs the oracle's own tail: tail 120 +0.029 % (W 200 and 1000); tail 150 +0.104 % (W 200), +0.153 % (W 1000) = 37.9222, new best known s10 order, saved as s10_best_37.922.ord; tail 180 -0.006 % (W 200), +0.107 % (W 1000). Without the cost term (TB_COST=0): tail 150 +0.054 %, tail 180 -0.12 %. -> the beam keeps (and slightly improves) the oracle's tail with the cost term.
- CONTROL (ctl.py): champion k1clk re-solving the same tail on the exact sub-instance (claude-v8/tail/sub.py), 9 sparse orders, better-of kept. Mean gain / CPU:
  tail 120: CLK 8 +0.214 % 0.54 s | CLK 2.55 +0.262 % 1.70 s | CLK 1 +0.280 % 4.23 s
  tail 150: CLK 8 +0.211 % 0.51 s (solo +0.250 % 0.58 s) | CLK 2.55 +0.312 % 1.67 s (solo +0.341 % 1.85 s) | CLK 1 +0.383 % 4.25 s
  tail 180: CLK 8 +0.241 % 0.53 s | CLK 2.55 +0.280 % 1.68 s (solo +0.313 % 1.84 s) | CLK 1 +0.400 % 3.91 s
  -> at equal CPU the control is ahead: about 0.5 s control +0.21..0.25 vs tailbeam W 200 tail 120 (0.66 s) +0.15; about 1.1-1.8 s control +0.31..0.34 vs tailbeam +0.23..0.25; about 4-5 s control +0.38..0.40 vs tailbeam +0.32 (tail 150, 5 s), +0.39 (tail 180, 8 s).
- Control at high compute: tail 150 CLK .35 +0.423 % (13.5 s); tail 180 CLK .35 +0.422 % (13.5 s), CLK .14 +0.422 % (33.7 s, identical orders: the champion is at its width cap). Tailbeam W 4000: tail 150 +0.438 % (19.5 s), tail 180 +0.545 % (31 s). -> the tailbeam only passes the control beyond about 15-20 s of CPU, where the control has saturated.
- Stacking (tail 150): tailbeam after the control (CLK 2.55 outputs) adds +0.023 % (W 200) / +0.031 % (W 1000); the control after tailbeam W 200 adds +0.175 % (total about +0.41 % for about 3 s, same as the control alone at 4 s). -> both find the same headroom; not complementary.
- Edge copies, quick check (lp9 s10, c06, t11; tail 150; about n/4 precedence edges like the official tests): tailbeam W 200 +0.000 % (raw beam -0.33 % vs the champion's own tail, 1.1 s), W 1000 +0.038 % (5.1 s; s10 +0.00, c06 +0.00, t11 +0.11); control CLK 8 +0.145 % (0.58 s), CLK 2.55 +0.143 % (1.8 s; c06 +0.36). The assignment relaxation is loose under precedence, so the tool does worse where it matters most.
- Step 3 (dense / windowed / full lp9) not run: its condition (at least +0.3 % under 0.6 s CPU on sparse) is not met; 0.6 s buys about +0.15 % (tail 120 W 200).
- VERDICT: the kill criterion is not triggered (+0.27..+0.39 % at W 1000), but the tool does not beat the existing control at equal CPU on any matched point, adds nothing on top of it, and is weaker with precedence edges. It only wins beyond about 15-20 s CPU (W 4000 tail 180 +0.545 % vs the control's ceiling +0.42 %). Not worth integrating as built. What it does show: per kept state the exact-assignment score is better than the champion's lookahead (W 4000 beats the champion at its 12000 width cap), but each state costs about 50x more.
- Files: tailbeam.cpp (+ binary), tb.sh, tbset.py, ctl.py, tb_results.txt (all raw lines), s10_best_37.922.ord.
