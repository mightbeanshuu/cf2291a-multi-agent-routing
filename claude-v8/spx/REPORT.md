# spx: sparse-family search improvements (agent run 15 Dec)

Harness: claude-v8/spx/ab.py (paired, every arm runs every (copy, rep), judge emulation ROUTE_SECONDS=4.75 ROUTE_CLOCK=2.55).
Sparse set = 12 copies: mirror7 t10 t23, ms7e t10_e1 t10_e2 t23_e1 t23_e2, lp16 s10a s10b s23a s23b, sp2 gs10a_.05 gs23a_.05.
Dense check set = mirror9 t01 t03 t11 t15. Raw lines: claude-v8/spx/results.txt.

## Calibration
- A/A (base vs base, 3 reps): -0.024 % se .094. 2x compute (ROUTE_CLOCK 1.275): +0.359 % se .087 (11/12).
  => the +0.5 % goal is MORE than one compute doubling on the copies.

## Profile (base, t10, macOS sample): fbGen 35 %, beam body (select, child build) 24 %, fbUpd 20 %, fbFull 20 %.

## 1. Link-filtered candidate emission (lf.cpp, SPXDN near band + top-SPXK out-links of last)
Stats: survivors sit at unplaced offset d 8-128 mostly, 85-97 % of them are top-16 out-links of the last agent.
Filtering emission cuts candidates 6-10x (props 114 M -> 12-21 M) but width does NOT rise (wavg 2511 -> 2343-2480):
the scan, not emission/selection, is the cost. Quality at equal width: 16/32 -0.111, 32/32 -0.118, 16/48 -0.118, 24/64 -0.131 % (se .07-.13).
A link-only generator would save at most the scan (~25 % of time ~ +0.1 %) and pay ~-0.12 % -> DEAD.

## 2. Ghost diagnostic (dg.cpp): where does a narrow beam lose the wide beam's path?
Ref = beam answer at 4x compute; narrow (judge) beam forced to keep the ref prefix alive and logs its rank.
- The ref prefix falls outside the beam at only 19-35 of 450 levels (t10, t23_e1, s10a), in bursts of 2-8 consecutive levels,
  at candidate rank 1.05-3x the width (one outlier 7x). Margin to the cut ~2-8e-4 in value (~0.1-0.3 of one strong link).
- Kept alive, the narrow beam ends exactly on the 4x answer (t10, s10a) or better (t23_e1 36.13 vs 36.06).
- At pruned levels the gap is not systematic: dV/dH swing +-0.003 with opposite signs on different copies (t10 mean dV -.0016 dH +.0012; s10a dV +.0009 dH -.0012).
  Ref states carry many holes (minRank lags max placed rank by 100-230); no single feature flags them.

## 3. Ghost injection of the incumbent (gh.cpp): beam round r>0 is forced to keep the best path so far alive
- 2 rounds + ghost (gh2) -0.142 % se .098; 3 rounds + ghost -0.377; 2 rounds plain best-of (nogh2) -0.298.
  The ghost is worth ~+0.16 % over a plain second round but halving the width costs more. Calibration-beam (W300) answer as ghost
  in the single main round: +0.056 % se .091 (noise). DEAD as a time split.

## 4. Further diagnostics and cheap structural knobs (all sparse, 12 copies x 2 reps, mean % vs base, se over copies)
- Ancestry: survivors coalesce 70-160 levels back at judge width (80-200 at 4x); 5-16 distinct ancestors 40 levels back. Beam not collapsed.
- minRank consensus: at most levels ALL survivors share the same oldest hole (minRank p10=p50=p90). At the ghost's pruned levels the
  4x path is an outlier in minRank (placed the hole earlier, or still holds it). Diversity quota on child minRank (dv.cpp, at most
  (1-f) of the width with the modal minRank): f .1 +0.066 (se .120), .2 -0.038 (.080), .35 +0.100 (.094) -> noise.
- Beam value range near the cut is not smaller at pruned levels (no "contested level" signal to widen on).
- Narrow ghost beams on a judge-width answer (gx.cpp, fixed width): W300/W600 never improve it, W1200 +0.05 % (+0.20 % with 5 % weight noise),
  each at ~half the main-beam cost -> iterated ghost beams (beam-LNS) cannot pay for themselves.
- Separate in/out lookahead weights (io.cpp): (1.3,.7) +0.069 (.145), (.7,1.3) -0.183, (1.2,1.2) -0.109, (.8,.8) -0.255 -> tuned already.
- Auction refresh period on sparse 8 -> 12/16/32: +0.097 (.132) / -0.040 / -0.047 -> flat.
- Far-forward lookahead fallbacks (ff.cpp: keep the 12 local in/out candidates, append the best 2-4 candidates from ranks x+129..x+320
  so a long-held hole sees partners near the frontier): FFK4 -0.224 (.141), FFK2 -0.182, in-only -0.070, out-only -0.370 -> DEAD.
- Fallback value of exhausted lookahead lists x0 / x.5 / x1.25 (fb.cpp): -0.054 / +0.008 / -0.025 -> the fallback does not matter.
- Auction computed once at k=0, never refreshed (ag_1000): +22 % width (wavg 2522 -> 3094 on t10) yet -0.006 % (se .092); refresh every 64: +0.007.
  => the auction refresh (fbFull, ~20 % of sparse time) is worth exactly what it costs.
- LS after the sparse beam gains NOTHING: final score == beam score on 6/6 sparse copies (t23 +0.0003 %). The beam stops at ~4.16 of 4.75 clock.
  Giving the beam that time (FBSECSP0 4.45 / FBRESS .25): +0.135 (se .104, 3 reps) then -0.049 (se .097, 4 reps) -> expected ~+0.06 %, invisible in noise.
- Re-runs (4 reps): minRank quota f .35 +0.032 (.097), calibration-beam ghost -0.100 (.093). Both noise.
- Mixed ranking side pool (MXR/MXD) already dead on sparse (FINDINGS 14 Dec 03:35), not re-run.

## Verdict
No general change reaches +0.5 % on the sparse copies. Every structural lever tried is flat within +-0.15 % (se ~.1):
candidate emission, auction refresh, lookahead list shape and weights, hole-diversity quotas, incumbent (ghost) re-beaming.
The sparse beam is at a balanced optimum where each component is worth about its run time; only raw width moves it
(+0.36 % per doubling locally). The +0.5 % target is worth ~2.5x compute on the copies; nothing here buys that.
Useful facts for the next attempt:
1. A judge-width beam already "verifies" the 4x answer: kept alive, the 4x path is never beaten; it is lost at only ~20-35 levels,
   by ~0.1-0.3 of one link in value, typically when the whole beam agrees on the oldest unplaced agent (minRank) and the better path disagrees.
2. Sparse post-beam LS is dead time (~12 % of the budget); a release could hand it to the beam for ~+0.06 % (not measurable locally).
3. Survivors are 85-97 % top-16 out-links of the last agent at unplaced offsets 8-128, but the bit scan (not emission/selection)
   dominates gen, so link-only generation cannot buy width cheaply.
No candidate.cpp produced.
