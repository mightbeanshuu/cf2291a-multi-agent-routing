# deep2/ — sparse / clustered / planted family gap (17 Dec 2026)

Base binary: deep2/big = gap2/big (T17 release + BIGW/BIGSEC/BIGSP caps). Judge-equivalent = ROUTE_SECONDS=1.85, BIGW=12000 BIGSEC=4.5.
Copies: sparse gs10a gs23a (genref, faithful) e10 e23 (ms7e) s10a s23a (lp16); clustered c6_1 c6_2 c19_1 c19_2 (faith/cl);
planted a09_2 a09_3 a22_2 a22_3 (faith/copies). Scorer bin/local_scorer.

## 0. Structure (stats.py, clu.py, backbone.py, dec.py)
- sparse gs10a: 80 % of S in [0,10), ~5 links >= 90 per row, 15 >= 80, 45 >= 50; R independent of S; Smith cost/B .625, champion .672.
  1x answers S/link 80.5, R/link .18-.19, regret .045-.051; 30x/60x: same S/link (80.8-81.3), slightly lower regret (.039-.045).
  Adjacent agents in the answer differ in Smith rank by ~50 on average. Gains 1x -> 60x are spread over all deciles of the order
  and over G / cost / risk with no common direction (glassy, as on dense).
- backbone: over 8 gs10a answers (1x..60x) only 50 links are in all of them, 85 in >= 7 of 8; mutual-best links are in the best
  answer only 39/225 times -> no backbone to contract (chain contraction / multilevel coarsening has nothing safe to fix).
- clustered c6_1: 9 clusters x 50 (S >= 55 components); intra S U[60,100], cross U[0,50). hbLS answers have 63-67 runs (mean run
  length ~7), intra S 88-89 / R .085, cross S 42 / R .06-.08; 1x -> 300x: runs 67 -> 63 and cost/B .7207 -> .7156 (gain mostly regret,
  as fresh/s2 found).

## 1. Reversed instance (rev.py: O'=pin, pin'=O, S'=S^T, R'=R^T, edges reversed, windows mirrored; cost of the reversed order equals
the original cost up to a constant, B shifted by the constant). Release at 1.85 s, 3 seeds, % vs forward 3-seed mean (gap2 1x):
gs10a -0.97, gs23a -0.83, e10 -0.72, e23 +0.18, s10a -0.68, s23a -0.39 -> mean -0.57 %. The forward beam is right; DEAD.

## 2. Union-graph merge (tour-merging test; uni.py zeroes S outside the union of parent links, release beam on it, scored on the
true instance). gs10a: 3 x 1x parents (34.68/34.74/34.76) -> merge returns parent s3 exactly (34.682) at 1x and 4x; 1x parents +
60x answer -> exactly the 60x answer (35.267); 8x/30x/60x parents -> exactly the best parent. Good answers share no recombinable
structure (as partition crossover found on dense). DEAD.

## 3. Clustered annealer (hbLS) speed (d.cpp = gap2/big.cpp + HBIT fixed-iteration mode + HBSTAT; HBQ = sequential Gumbel
table reads instead of one xorshift per scanned position; HBF = scan with closed-form cost deltas from the prefix arrays,
position-indexed window arrays LP/RP and CSR edge lists). Exact: HBF gives bit-identical answers at fixed iterations.
- c6_1, 12 M iterations: base 3.89 s user, HBQ+HBF 3.76 s (1.03x). 3 M: 1.02 vs 0.89 (noisy machine). The scan is ~2.5 cycles
  per scanned position and L1-resident; neither the RNG chain nor the gathers are the limit. No cheap 2x; a hand-SIMD scan would
  be needed and 2x hbLS iterations is only worth ~+0.1 % on clustered (gap2: 8x = +0.34 %).
- Edge-rich clustered copies (c6_1e etc.: rewire_w.py, m = n, edges consistent with a 1x hbLS answer of seed 3; hidden #6/#19
  have m = n per probe PN, our faith/cl copies have m = 0): hbLS runs 1.30-1.43x SLOWER per iteration with edges (per-candidate
  edge loop). CSR lists recover only ~5 %.
- Edge bitmask check (HBE: OR of successor/predecessor bit rows of the moved segment, one bit test per scanned position instead of
  the per-candidate edge loop; bit-identical answers at fixed iterations): c6_1e 1.99/2.04 -> 1.81/1.92 s, c19_1e 1.68/1.73 ->
  1.51/1.64 s for 6 M iterations (1.06-1.11x). Exact but too small to matter (~+0.02 % expected on hidden #6/#19).

## 4. Completion test on sparse (gs10a, release dump at depth 200 of 450, W 1151; 55 states = key top 25 + every 40th rank;
each completed twice by a 2x-time release beam on the suffix instance, cmpl/bigc with FSPAR=1 so the suffix keeps the sparse route)
- completion spread across states 1.6 % of score, completion noise 0.15 % -> the states really differ.
- corr(beam key, completion) +0.12 (first try without FSPAR: -0.06); holes +0.10, front lag +0.22, exact assignment
  value of the remainder (ap.cpp, D 100) +0.23, D 200 -0.04. Best completion = the real answer's ancestor (key rank 26).
- => inside the sparse beam the key barely ranks mid-depth states; no cheap feature fixes it (SE of corr ~0.13 with 55 states).

## 5. Lead from experiments/codex-913: endpoint corrections in the future-link estimate (mode 7, mode 4)
Before making it cheap, checked whether the FIXED-WIDTH quality gain is real on more copies. Probe = their continuation_probe.cpp
(ep/cprobe, CONT_MODE, CONT_WEIGHT=1), reference orders = release 1.85 s answers (ep/ref), 12 sparse copies (mirror7 t10 t23,
ms7e t10_e1 t10_e2 t23_e1 t23_e2, lp16 s10a s10b s23a s23b, sp2 gs10a gs23a), deterministic at fixed width; ep/run.sh, ep/summ.py,
raw ep/res.txt. % vs mode 0 at the same width, se over copies:
| arm | W 1500 | W 3000 | W 6000 | pooled (36) | CPU vs mode 0 |
|---|---|---|---|---|---|
| mode 7 (corrected) | -0.190 (se .193, 4/12) | +0.029 (.126, 7/12) | +0.105 (.151, 7/12) | ~ -0.02 | x6.1-6.3 |
| mode 4 (free sink) | -0.131 (.229, 4/12) | +0.240 (.158, 8/12) | +0.052 (.088, 8/12) | ~ +0.05 | x4.1-4.4 |
Per-copy swings are +-0.5-1.6 % (fixed-width chaos), so their 4-copy +0.17 % was noise. At fixed width neither correction
beats the base by the +0.1 % bar, so no cheap (cached / two-stage) version can win at equal time: its ceiling is the fixed-width
gain (~0) minus any remaining overhead. Not implemented further. DEAD.

## Verdict (17 Dec)
No variant wins on sparse, clustered or planted. Measured: reversed instance -0.57 % (sparse, 6 copies x 3 seeds); union-graph
merge = best parent exactly; endpoint corrections (mode 7 / mode 4) ~0 at fixed width on 12 sparse copies x 3 widths at 4-6x CPU;
hbLS scan rewrites (sequential Gumbel, closed-form cost, CSR, edge bitmask) exact but only 1.03-1.11x faster. The sparse beam key
barely ranks mid-depth states (corr .12 with completions) and no cheap feature (holes, front lag, assignment value) fixes it.
Planted (#9/#22) behaves like dense with narrow windows; its +0.3 % at 30x is beam width, which is deep1's lever. Nothing to merge.
Optional exact speedups kept in d.cpp (HBF=1 HBE=1): bit-identical hbLS answers, worth ~+0.02 % on edge-rich clustered tests.
